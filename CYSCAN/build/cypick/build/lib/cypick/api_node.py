#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from rclpy.executors import SingleThreadedExecutor
from flask import Flask, request, jsonify
from cypick_msgs.srv import LineItem
from std_msgs.msg import Bool
import threading

app = Flask(__name__)
_logger = rclpy.logging.get_logger('api_node')

# --- Background ROS subscriber for system state ---
_state = {'robot_ready': False, 'autobagger_connected': False, 'autobagger_mode_on': False}

class StateListener(Node):
    def __init__(self):
        super().__init__('api_state_listener')
        self.create_subscription(Bool, '/robot_ready', self._on_robot_ready, 10)
        self.create_subscription(Bool, '/autobagger_connected', self._on_autobagger, 10)

    def _on_robot_ready(self, msg):
        _state['robot_ready'] = msg.data

    def _on_autobagger(self, msg):
        _state['autobagger_connected'] = msg.data

_state_node = None
_state_executor = None

def _spin_state_listener():
    global _state_node, _state_executor
    _state_node = StateListener()
    _state_executor = SingleThreadedExecutor()
    _state_executor.add_node(_state_node)
    _state_executor.spin()



@app.after_request
def add_cors_headers(response):
    response.headers['Access-Control-Allow-Origin'] = '*'
    response.headers['Access-Control-Allow-Methods'] = 'POST, GET, OPTIONS'
    response.headers['Access-Control-Allow-Headers'] = 'Content-Type, Authorization'
    return response


@app.route('/api/line_item', methods=['OPTIONS'])
def handle_options():
    return '', 204



@app.route('/api/line_item', methods=['POST'])
def line_item():
    try:
        # Extract request data
        data = request.get_json()
        _logger.info('----------------------------------------------------------')
        _logger.info(f"Received line item request via REST API from WMS: {data}")
        
        if not data:
            return jsonify({'success': False, 'message': 'No JSON data received'}), 400

        # --- Pre-flight checks ---
        if not _state['robot_ready']:
            _logger.warn("REJECTED: robot not ready")
            return jsonify({'success': False, 'message': 'No robot connected'}), 503

        zpl_data_base64_check = data.get('zpl_data_base64', '') or ''
        pick_current_check = int(data.get('pick_current', 1))
        pick_total_check = int(data.get('pick_total', 1))
        if zpl_data_base64_check:
            if not _state['autobagger_connected']:
                _logger.warn("REJECTED: autobagger not connected, ZPL label not sent")
                return jsonify({'success': False, 'message': 'Autobagger not connected, no ZPL label sent'}), 503
            _state['autobagger_mode_on'] = True
        elif pick_current_check != pick_total_check:
            _state['autobagger_mode_on'] = False
            _logger.info(f"No ZPL and pick {pick_current_check}/{pick_total_check}, autobagger_mode_on set to False")

        # Required
        sku = data.get('sku')
        quantity = data.get('quantity')
        
        # Validate required fields
        if sku is None:
            return jsonify({'success': False, 'message': 'Missing required field: sku'}), 400
        if quantity is None:
            return jsonify({'success': False, 'message': 'Missing required field: quantity'}), 400

        # Optional with defaults
        pick_current = data.get('pick_current', 1)
        pick_total = data.get('pick_total', 1)

        # Dimensions mapping:
        # - API provides width, length, height (in dimensional_units)
        # - Our LineItem expects width + depth (use length -> depth)
        expected_width = float(data.get('width', 0.0) or 0.0)
        expected_length = float(data.get('length', 0.0) or 0.0)

        # Units & tolerance (optional)
        units = (data.get('dimensional_units') or data.get('units') or '').strip().lower()
        if units not in {'mm', 'in', 'm'}:
            # Treat invalid/empty as "none": downstream will disable the size gate
            units = None

        tolerance_pct = data.get('tolerance_pct', None)
        if tolerance_pct is not None:
            try:
                tolerance_pct = float(tolerance_pct)
                if tolerance_pct <= 0.0:
                    tolerance_pct = None
            except (TypeError, ValueError):
                tolerance_pct = None

        # Other ancillary fields (ignored by the ROS service but accepted by API)
        zpl_data_base64 = data.get('zpl_data_base64', '') or ''
        # weight & weight_units are accepted in JSON but not used here
        # height is currently unused by LineItem

        # Call the line item service
        result = call_line_item_service(
            sku=sku,
            quantity=quantity,
            pick_current=pick_current,
            pick_total=pick_total,
            expected_width=expected_width,
            expected_length=expected_length,
            zpl_data_base64=zpl_data_base64,
            units=units,
            tolerance_pct=tolerance_pct,
            autobagger_mode=_state['autobagger_mode_on'],
        )

        if result:
            if int(pick_current) == int(pick_total):
                _state['autobagger_mode_on'] = False
                _logger.info(f"End of order (pick {pick_current}/{pick_total}), autobagger_mode_on reset to False")
            return jsonify({
                'success': result.success,
                'message': result.message
            })
        else:
            return jsonify({
                'success': False,
                'message': 'Service call failed or timed out'
            }), 500

    except (ValueError, TypeError) as e:
        _logger.error(f"Validation error: {e}")
        return jsonify({'success': False, 'message': f'Invalid data type: {str(e)}'}), 400
    except Exception as e:
        _logger.error(f"Error processing request: {e}")
        return jsonify({'success': False, 'message': str(e)}), 500


@app.route('/health', methods=['GET'])
def health():
    from cypick.version import BUILD_STRING
    return jsonify({'status': 'healthy', 'service': 'api_bridge', 'build_string': BUILD_STRING})




# call ROS2 /line_item service
def call_line_item_service(
    sku,
    quantity,
    pick_current,
    pick_total,
    expected_width,
    expected_length,
    zpl_data_base64,
    units=None,
    tolerance_pct=None,
    autobagger_mode=False,
):
    """Call the ROS2 /line_item service - creates a temporary node for each call."""
    node = None
    try:
        # Create temporary node and client
        node = rclpy.create_node('temp_line_item_client')
        client = node.create_client(LineItem, '/line_item')
        
        # Wait for service to be available
        # Service wait timeout loaded from config or default
        _svc_wait = 2.0
        _svc_call = 160.0
        try:
            import os as _os, yaml as _yaml
            from ament_index_python.packages import get_package_share_directory as _gpsd
            _cp = _os.path.join(_gpsd('cypick'), 'config', 'system_config.yaml')
            with open(_cp, 'r') as _f:
                _ac = _yaml.safe_load(_f).get('api_node', {})
            _svc_wait = _ac.get('service_wait_timeout', 2.0)
            _svc_call = _ac.get('service_call_timeout', 160.0)
        except Exception:
            pass

        if not client.wait_for_service(timeout_sec=_svc_wait):
            _logger.error("ROS2 /line_item service not available")
            return None
        
        # Create and populate service request
        req = LineItem.Request()
        req.sku = str(sku)
        req.quantity = int(quantity)
        req.pick_current = int(pick_current)
        req.pick_total = int(pick_total)
        req.expected_width = float(expected_width)
        req.expected_length = float(expected_length)
        req.zpl_data_base64 = str(zpl_data_base64)
        req.autobagger_mode = bool(autobagger_mode)

        # Optional fields (only set if they exist on the request type)
        # Units: "mm" | "in" | "m"
        if hasattr(req, 'units') and units is not None:
            req.units = str(units).strip().lower()
        if hasattr(req, 'tolerance_pct') and (tolerance_pct is not None):
            req.tolerance_pct = float(tolerance_pct)

        _logger.info(
            "Calling ROS2 /line_item: "
            f"SKU={req.sku}, Qty={req.quantity}, Pick {req.pick_current}/{req.pick_total}, "
            f"Expected Width={req.expected_width}, Expected Length={req.expected_length}, "
            f"Units={getattr(req, 'units', '(n/a)')}, Tol%={getattr(req, 'tolerance_pct', '(n/a)')}"
        )
        # Call service and wait for result
        future = client.call_async(req)
        rclpy.spin_until_future_complete(node, future, timeout_sec=_svc_call)
        
        if future.done():
            result = future.result()
            _logger.info(f"Service response: success={result.success}, message={result.message}")
            return result
        else:
            _logger.error("Service call timed out")
            return None
            
    except Exception as e:
        _logger.error(f"Exception during service call: {e}")
        return None
    finally:
        # Always clean up the node
        if node is not None:
            node.destroy_node()




def main(args=None):
    """Entry point for ROS2 run command"""
    from cypick.singleton import acquire_lock
    acquire_lock('api_node')
    # Initialize ROS2
    rclpy.init(args=args)

    # Load config for flask host/port and service timeouts
    import os, yaml
    from ament_index_python.packages import get_package_share_directory
    flask_host = '0.0.0.0'
    flask_port = 5000
    try:
        cfg_path = os.path.join(get_package_share_directory('cypick'), 'config', 'system_config.yaml')
        with open(cfg_path, 'r') as f:
            full_config = yaml.safe_load(f)
        api_cfg = full_config.get('api_node', {})
        flask_host = api_cfg.get('flask_host', '0.0.0.0')
        flask_port = api_cfg.get('flask_port', 5000)
    except Exception as e:
        _logger.warn(f'Could not load system_config.yaml for api_node: {e}, using defaults')

    # Start background state listener
    t = threading.Thread(target=_spin_state_listener, daemon=True)
    t.start()

    from cypick.version import log_version_banner_plain
    log_version_banner_plain(_logger.info)
    _logger.info(f"Starting Flask server on {flask_host}:{flask_port}")
    _logger.info("Waiting for ROS2 /line_item service to become available...")

    try:
        app.run(host=flask_host, port=flask_port)
    except KeyboardInterrupt:
        _logger.info("Shutting down...")
    finally:
        if _state_executor is not None:
            _state_executor.shutdown()
        if _state_node is not None:
            _state_node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
