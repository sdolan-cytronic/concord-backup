#!/usr/bin/env python3

"""URScript generator for Universal Robots arms for Cytronic pick-and-place operations."""

import yaml
from typing import Dict, Optional, Tuple


# Default fallback constants (used only when config key is missing)
_DEFAULT_VACUUM_OUTPUT = 4
_DEFAULT_AUTOBAG_CYCLE_OUTPUT = 0
_DEFAULT_AUTOBAG_READY_INPUT = 0
_DEFAULT_AUTOBAG_ERROR_INPUT = 1
_DEFAULT_SUCTION_SENSOR_TOOL_PIN = 1
_DEFAULT_MAX_ACC = 1.2
_DEFAULT_MAX_VEL = 0.5
_DEFAULT_ROBOT_MOVING_REG = 12
_DEFAULT_ROBOT_IN_BIN_REG = 13
_DEFAULT_BLEND_LARGE = 0.2
_DEFAULT_BLEND_MEDIUM = 0.15
_DEFAULT_BLEND_SMALL = 0.1
_DEFAULT_VACUUM_START_DELAY = 0.1
_DEFAULT_AUTOBAG_PULSE_DURATION = 2.0
_DEFAULT_AUTOBAG_POLL_SLEEP = 0.1



def generate_original_complete_bin_to_tote_move_script(source_pose: Dict[str, float],
                                                       dest_pose: Dict[str, float],
                                                       config: Dict) -> str:
    """Generate URScript for complete pick-and-place movement."""
    acc = config.get('max_acc', _DEFAULT_MAX_ACC)
    vel = config.get('max_vel', _DEFAULT_MAX_VEL)
    ori = config.get('default_orientation', {'rx': -3.14159, 'ry': -0.265, 'rz': 0.0})
    rx, ry, rz = ori['rx'], ori['ry'], ori['rz']
    vac_pin = config.get('vacuum_output', _DEFAULT_VACUUM_OUTPUT)
    suction_pin = config.get('suction_sensor_tool_pin', _DEFAULT_SUCTION_SENSOR_TOOL_PIN)
    moving_reg = config.get('robot_moving_rtde_register', _DEFAULT_ROBOT_MOVING_REG)
    in_bin_reg = config.get('robot_in_or_over_bin_rtde_register', _DEFAULT_ROBOT_IN_BIN_REG)
    blend_large = config.get('urscript_blend_radius_large', _DEFAULT_BLEND_LARGE)
    blend_small = config.get('urscript_blend_radius_small', _DEFAULT_BLEND_SMALL)
    vac_start_delay = config.get('urscript_vacuum_start_delay', _DEFAULT_VACUUM_START_DELAY)

    script = (
        'def complete_move_script():\n'
        '    # Signal robot moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 1)\n'
        '    # Signal robot in bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 1)\n'
    )
    
    # Start at home position outside bin
    script += (
        f'    curr_pose = get_actual_tcp_pose()\n'
        f'    textmsg("Current 3:", {rx})\n'
        f'    textmsg("Current 4:", {ry})\n'
        f'    textmsg("Current 5:", {rz})\n'
        f'    target_pose = p[{config["safe_high_outside_port_diagonal_to_tote_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_outside_port_diagonal_to_tote_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_outside_port_diagonal_to_tote_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_large})\n'
    )

    # Move over bin top to first intermediate pose
    script += (
        f'    target_pose = p[{config["safe_high_bin_center_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_small})\n'
    )

    # Initial approach motion
    approach_z = source_pose["z"] + config["approach_height"]
    script += (
        f'    target_pose = p[{source_pose["x"]:.3f}, '
        f'                    {source_pose["y"]:.3f}, '
        f'                    {approach_z:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel})\n'
    )

    # Turn on suction
    script += (
        f'    set_digital_out({vac_pin}, True)\n'
        f'    sleep({vac_start_delay})\n'
    )
    
    # Descend until good suction detected or limits reached
    floor_limit = config['floor']
    max_depth = source_pose["z"] - config["max_penetration_depth"]
    safe_depth = max(max_depth, floor_limit)

    suction_sensor_enabled = config.get('suction_sensor_enabled', True)
    if suction_sensor_enabled:
        script += (
            f'    # Search for contact with suction feedback\n'
            f'    target_z = {source_pose["z"]:.3f}\n'
            f'    floor_limit = {safe_depth:.3f}\n'
            f'    step_size = {config["search_step_size"]:.4f}\n'
            f'    search_vel = {config["search_velocity"]:.3f}\n'
            f'    \n'
            f'    # Descend until suction achieved or limit reached\n'
            f'    current_z = target_z\n'
            f'    suction_achieved = False\n'
            f'    while current_z > floor_limit and not suction_achieved:\n'
            f'        target_pose = p[{source_pose["x"]:.3f}, '
            f'                        {source_pose["y"]:.3f}, '
            f'                        current_z, '
            f'                        {rx}, {ry}, {rz}]\n'
            f'        movel(target_pose, a={acc}/2, v=search_vel)\n'
            f'        \n'
            f'        # Check for good suction (Tool Digital Input {suction_pin})\n'
            f'        if get_tool_digital_in({suction_pin}):\n'
            f'            suction_achieved = True\n'
            f'        else:\n'
            f'            current_z = current_z - step_size\n'
            f'        end\n'
            f'    end\n'
            f'    \n'
        )
    else:
        # No suction sensor: move directly to target Z without sensor feedback
        script += (
            f'    # No suction sensor: move directly to pick point\n'
            f'    target_pose = p[{source_pose["x"]:.3f}, '
            f'                    {source_pose["y"]:.3f}, '
            f'                    {source_pose["z"]:.3f}, '
            f'                    {rx}, {ry}, {rz}]\n'
            f'    movel(target_pose, a={acc}/2, v={config["search_velocity"]:.3f})\n'
        )

    # Delay to get good grip
    script += (
        f'    sleep({config["pick_suction_on_get_grip_delay_time"]})\n'
    )

    # Lift to first intermediate pose inside bin
    script += (
        f'    target_pose = p[{config["safe_high_bin_center_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_large})\n'
    )

    # Lift to second intermediate pose outside bin
    script += (
        f'    target_pose = p[{config["safe_high_outside_port_diagonal_to_tote_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_outside_port_diagonal_to_tote_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_outside_port_diagonal_to_tote_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_large})\n'
    )

    # Indicate out of bin
    script += (
        '    # Signal robot safely out of bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 0)\n'
    )

    # Move to destination drop point
    script += (
        f'    target_pose = p[{dest_pose["x"]:.3f}, '
        f'                    {dest_pose["y"]:.3f}, '
        f'                    {dest_pose["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel})\n'
    )

    # Turn off suction
    script += (
        f'    set_digital_out({vac_pin}, False)\n'
    )

    # Delay to drop object
    script += (
        f'    sleep({config["drop_suction_off_delay_time"]})\n'
    )

    # Return to home position
    script += (
        f'    target_pose = p[{config["safe_high_outside_port_diagonal_to_tote_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_outside_port_diagonal_to_tote_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_outside_port_diagonal_to_tote_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel})\n'
    )

    # Signal movement complete
    script += (
        '    # Signal robot stopped moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 0)\n'
    )
    
    script += (
        'end\n'
        'complete_move_script()\n'
    )  
    return script


# ----------------------------------------------------------------------------------------------
def generate_robot_arm_move_from_home_to_bin_pick_script(source_pose: Dict[str, float],
                                                         config: Dict) -> str:
    """Generate URScript to move from home to pick from bin"""
    acc = config.get('max_acc', _DEFAULT_MAX_ACC)
    vel = config.get('max_vel', _DEFAULT_MAX_VEL)
    ori = config.get('default_orientation', {'rx': -3.14159, 'ry': -0.265, 'rz': 0.0})
    rx, ry, rz = ori['rx'], ori['ry'], ori['rz']
    vac_pin = config.get('vacuum_output', _DEFAULT_VACUUM_OUTPUT)
    suction_pin = config.get('suction_sensor_tool_pin', _DEFAULT_SUCTION_SENSOR_TOOL_PIN)
    moving_reg = config.get('robot_moving_rtde_register', _DEFAULT_ROBOT_MOVING_REG)
    in_bin_reg = config.get('robot_in_or_over_bin_rtde_register', _DEFAULT_ROBOT_IN_BIN_REG)
    blend_small = config.get('urscript_blend_radius_small', _DEFAULT_BLEND_SMALL)
    vac_start_delay = config.get('urscript_vacuum_start_delay', _DEFAULT_VACUUM_START_DELAY)

    script = (
        'def home_to_bin_pick_script():\n'
        '    # Signal robot moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 1)\n'
        '    # Signal robot in bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 1)\n'
    )

    # Move from home to bin center
    script += (
        f'    target_pose = p[{config["safe_high_bin_center_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_small})\n'
    )
    
    # Initial approach motion
    approach_z = source_pose["z"] + config["approach_height"]
    script += (
        f'    target_pose = p[{source_pose["x"]:.3f}, '
        f'                    {source_pose["y"]:.3f}, '
        f'                    {approach_z:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel})\n'
    )
    
    # Turn on suction
    script += (
        f'    set_digital_out({vac_pin}, True)\n'
        f'    sleep({vac_start_delay})\n'
    )

    # Descend until good suction detected or limits reached
    floor_limit = config['floor']
    max_depth = source_pose["z"] - config["max_penetration_depth"]
    safe_depth = max(max_depth, floor_limit)

    suction_sensor_enabled = config.get('suction_sensor_enabled', True)
    if suction_sensor_enabled:
        script += (
            f'    # Search for contact with suction feedback\n'
            f'    target_z = {source_pose["z"]:.3f}\n'
            f'    floor_limit = {safe_depth:.3f}\n'
            f'    step_size = {config["search_step_size"]:.4f}\n'
            f'    search_vel = {config["search_velocity"]:.3f}\n'
            f'    \n'
            f'    # Descend until suction achieved or limit reached\n'
            f'    current_z = target_z\n'
            f'    suction_achieved = False\n'
            f'    while current_z > floor_limit and not suction_achieved:\n'
            f'        target_pose = p[{source_pose["x"]:.3f}, '
            f'                        {source_pose["y"]:.3f}, '
            f'                        current_z, '
            f'                        {rx}, {ry}, {rz}]\n'
            f'        movel(target_pose, a={acc}/2, v=search_vel)\n'
            f'        \n'
            f'        # Check for good suction (Tool Digital Input {suction_pin})\n'
            f'        if get_tool_digital_in({suction_pin}):\n'
            f'            suction_achieved = True\n'
            f'        else:\n'
            f'            current_z = current_z - step_size\n'
            f'        end\n'
            f'    end\n'
            f'    \n'
        )
    else:
        # No suction sensor: move directly to pick point without sensor feedback
        script += (
            f'    # No suction sensor: move directly to pick point\n'
            f'    target_pose = p[{source_pose["x"]:.3f}, '
            f'                    {source_pose["y"]:.3f}, '
            f'                    {source_pose["z"]:.3f}, '
            f'                    {rx}, {ry}, {rz}]\n'
            f'    movel(target_pose, a={acc}/2, v={config["search_velocity"]:.3f})\n'
        )

    # Delay to get good grip
    script += (
        f'    sleep({config["pick_suction_on_get_grip_delay_time"]})\n'
    )

    # Signal movement complete
    script += (
        '    # Signal robot stopped moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 0)\n'
    )

    script += (
        'end\n'
        'home_to_bin_pick_script()\n'
    )
    return script


# ----------------------------------------------------------------------------------------------
def generate_robot_arm_move_from_bin_thru_home_to_tote_script(dest_pose: Dict[str, float],
                                                                 config: Dict) -> str:
    """Generate URScript for move from inside bin (having picked up object) to tote (drop-off when picking) via home."""
    acc = config.get('max_acc', _DEFAULT_MAX_ACC)
    vel = config.get('max_vel', _DEFAULT_MAX_VEL)
    ori = config.get('default_orientation', {'rx': -3.14159, 'ry': -0.265, 'rz': 0.0})
    rx, ry, rz = ori['rx'], ori['ry'], ori['rz']
    moving_reg = config.get('robot_moving_rtde_register', _DEFAULT_ROBOT_MOVING_REG)
    in_bin_reg = config.get('robot_in_or_over_bin_rtde_register', _DEFAULT_ROBOT_IN_BIN_REG)
    blend_large = config.get('urscript_blend_radius_large', _DEFAULT_BLEND_LARGE)

    script = (
        'def bin_thru_home_to_tote_script():\n'
        '    # Signal robot moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 1)\n'
        '    # Signal robot in bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 1)\n'
    )

    # Lift to bin center
    script += (
        f'    target_pose = p[{config["safe_high_bin_center_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_large})\n'
    )

    # Move to home position
    script += (
        f'    target_pose = p[{config["home_pose"]["x"]:.3f}, '
        f'                    {config["home_pose"]["y"]:.3f}, '
        f'                    {config["home_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_large})\n'
    )

    # Indicate out of bin
    script += (
        '    # Signal robot safely out of bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 0)\n'
    )

    # Move to outside port
    script += (
        f'    target_pose = p[{config["safe_high_outside_port_diagonal_to_tote_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_outside_port_diagonal_to_tote_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_outside_port_diagonal_to_tote_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_large})\n'
    )

    # Move to destination drop point
    script += (
        f'    target_pose = p[{dest_pose["x"]:.3f}, '
        f'                    {dest_pose["y"]:.3f}, '
        f'                    {dest_pose["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel})\n'
    )

    # Signal movement complete
    script += (
        '    # Signal robot stopped moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 0)\n'
    )

    script += (
        'end\n'
        'bin_thru_home_to_tote_script()\n'
    )
    return script


# ----------------------------------------------------------------------------------------------
# failed pick, back to home for retry
def generate_robot_arm_move_from_bin_to_home_position_script(config: Dict) -> str:
    """Generate URScript to move from bin (after failed pick) back to home position."""
    acc = config.get('max_acc', _DEFAULT_MAX_ACC)
    vel = config.get('max_vel', _DEFAULT_MAX_VEL)
    ori = config.get('default_orientation', {'rx': -3.14159, 'ry': -0.265, 'rz': 0.0})
    rx, ry, rz = ori['rx'], ori['ry'], ori['rz']
    moving_reg = config.get('robot_moving_rtde_register', _DEFAULT_ROBOT_MOVING_REG)
    in_bin_reg = config.get('robot_in_or_over_bin_rtde_register', _DEFAULT_ROBOT_IN_BIN_REG)
    blend_large = config.get('urscript_blend_radius_large', _DEFAULT_BLEND_LARGE)

    script = (
        'def bin_to_home_script():\n'
        '    # Signal robot moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 1)\n'
        '    # Signal robot in bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 1)\n'
    )

    # Lift to first intermediate pose inside bin
    script += (
        f'    target_pose = p[{config["safe_high_bin_center_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_large})\n'
    )

    # Move to home position
    script += (
        f'    target_pose = p[{config["home_pose"]["x"]:.3f}, '
        f'                    {config["home_pose"]["y"]:.3f}, '
        f'                    {config["home_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel})\n'
    )

    # Indicate out of bin
    script += (
        '    # Signal robot safely out of bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 0)\n'
    )

    # Signal movement complete
    script += (
        '    # Signal robot stopped moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 0)\n'
    )

    script += (
        'end\n'
        'bin_to_home_script()\n'
    )
    return script


# --------------------------------------------------------------------------------
def generate_robot_arm_drop_item_script(config: Dict) -> str:
    """Generate URScript to drop item by turning off suction."""
    vac_pin = config.get('vacuum_output', _DEFAULT_VACUUM_OUTPUT)
    script = (
        'def drop_item_script():\n'
        f'    set_digital_out({vac_pin}, False)\n'
        f'    sleep({config["drop_suction_off_delay_time"]})\n'
        'end\n'
        'drop_item_script()\n'
    )
    return script


# --------------------------------------------------------------------------------
def generate_robot_arm_drop_item_into_autobagger_script(config: Dict) -> str:
    """Generate URScript to drop item by turning off suction, then cycle the autobagger."""
    vac_pin = config.get('vacuum_output', _DEFAULT_VACUUM_OUTPUT)
    bag_cycle = config.get('autobag_cycle_output', _DEFAULT_AUTOBAG_CYCLE_OUTPUT)
    bag_ready = config.get('autobag_ready_input', _DEFAULT_AUTOBAG_READY_INPUT)
    bag_error = config.get('autobag_error_input', _DEFAULT_AUTOBAG_ERROR_INPUT)
    pulse_dur = config.get('urscript_autobag_cycle_pulse_duration', _DEFAULT_AUTOBAG_PULSE_DURATION)
    poll_sleep = config.get('urscript_autobag_poll_sleep', _DEFAULT_AUTOBAG_POLL_SLEEP)
    script = (
        'def drop_item_script():\n'
        f'    set_digital_out({vac_pin}, False)\n'
        f'    sleep({config["drop_suction_off_delay_time"]})\n'
        '    \n'
        '    # --- Autobagger cycle ---\n'
        f'    # Wait for bagger ready (I{bag_ready}) and no error (I{bag_error})\n'
        f'    while not get_digital_in({bag_ready}) or get_digital_in({bag_error}):\n'
        f'        sleep({poll_sleep})\n'
        f'    end\n'
        f'    # Activate D{bag_cycle} to cycle the bagger\n'
        f'    set_digital_out({bag_cycle}, True)\n'
        f'    sleep({pulse_dur})\n'
        f'    set_digital_out({bag_cycle}, False)\n'
        'end\n'
        'drop_item_script()\n'
    )
    return script



# --------------------------------------------------------------------------------
def generate_robot_arm_cycle_autobagger_script(config: Dict) -> str:
    """Generate URScript to cycle the autobagger (wait for ready, pulse cycle output)."""
    moving_reg = config.get('robot_moving_rtde_register', _DEFAULT_ROBOT_MOVING_REG)
    bag_cycle = config.get('autobag_cycle_output', _DEFAULT_AUTOBAG_CYCLE_OUTPUT)
    bag_ready = config.get('autobag_ready_input', _DEFAULT_AUTOBAG_READY_INPUT)
    bag_error = config.get('autobag_error_input', _DEFAULT_AUTOBAG_ERROR_INPUT)
    pulse_dur = config.get('urscript_autobag_cycle_pulse_duration', _DEFAULT_AUTOBAG_PULSE_DURATION)
    poll_sleep = config.get('urscript_autobag_poll_sleep', _DEFAULT_AUTOBAG_POLL_SLEEP)
    script = (
        'def cycle_autobagger_script():\n'
        f'    write_output_integer_register({moving_reg}, 1)\n'
        f'    # Wait for bagger ready (I{bag_ready}) and no error (I{bag_error})\n'
        f'    while not get_digital_in({bag_ready}) or get_digital_in({bag_error}):\n'
        f'        sleep({poll_sleep})\n'
        f'    end\n'
        f'    # Activate D{bag_cycle} to cycle the bagger\n'
        f'    set_digital_out({bag_cycle}, True)\n'
        f'    sleep({pulse_dur})\n'
        f'    set_digital_out({bag_cycle}, False)\n'
        f'    write_output_integer_register({moving_reg}, 0)\n'
        'end\n'
        'cycle_autobagger_script()\n'
    )
    return script


# ----------------------------------------------------------------------------------------------
# done single or last quantity items, back to home
def generate_robot_arm_move_from_tote_to_home_position_script(config: Dict) -> str:
    """Generate URScript to move from tote (drop-off during picking) point back to home position."""
    acc = config.get('max_acc', _DEFAULT_MAX_ACC)
    vel = config.get('max_vel', _DEFAULT_MAX_VEL)
    ori = config.get('default_orientation', {'rx': -3.14159, 'ry': -0.265, 'rz': 0.0})
    rx, ry, rz = ori['rx'], ori['ry'], ori['rz']
    moving_reg = config.get('robot_moving_rtde_register', _DEFAULT_ROBOT_MOVING_REG)
    in_bin_reg = config.get('robot_in_or_over_bin_rtde_register', _DEFAULT_ROBOT_IN_BIN_REG)

    script = (
        'def tote_to_home_script():\n'
        '    # Signal robot moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 1)\n'
        '    # Signal robot in bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 0)\n'
    )

    # Return to home position
    script += (
        f'    target_pose = p[{config["home_pose"]["x"]:.3f}, '
        f'                    {config["home_pose"]["y"]:.3f}, '
        f'                    {config["home_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel})\n'
    )

    # Signal movement complete
    script += (
        '    # Signal robot stopped moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 0)\n'
    )

    script += (
        'end\n'
        'tote_to_home_script()\n'
    )
    return script



# ----------------------------------------------------------------------------------------------
def generate_robot_arm_move_from_tote_thru_home_to_repick_from_binscript(source_pose: Dict[str, float],
                                                                         config: Dict) -> str:
    acc = config.get('max_acc', _DEFAULT_MAX_ACC)
    vel = config.get('max_vel', _DEFAULT_MAX_VEL)
    ori = config.get('default_orientation', {'rx': -3.14159, 'ry': -0.265, 'rz': 0.0})
    rx, ry, rz = ori['rx'], ori['ry'], ori['rz']
    vac_pin = config.get('vacuum_output', _DEFAULT_VACUUM_OUTPUT)
    suction_pin = config.get('suction_sensor_tool_pin', _DEFAULT_SUCTION_SENSOR_TOOL_PIN)
    moving_reg = config.get('robot_moving_rtde_register', _DEFAULT_ROBOT_MOVING_REG)
    in_bin_reg = config.get('robot_in_or_over_bin_rtde_register', _DEFAULT_ROBOT_IN_BIN_REG)
    blend_large = config.get('urscript_blend_radius_large', _DEFAULT_BLEND_LARGE)
    blend_medium = config.get('urscript_blend_radius_medium', _DEFAULT_BLEND_MEDIUM)
    vac_start_delay = config.get('urscript_vacuum_start_delay', _DEFAULT_VACUUM_START_DELAY)

    script = (
        'def tote_move_to_bin_to_repick_script():\n'
        '    # Signal robot moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 1)\n'
        '    # Signal robot in bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 0)\n'
    )

    # Move to outside port
    script += (
        f'    target_pose = p[{config["safe_high_outside_port_diagonal_to_tote_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_outside_port_diagonal_to_tote_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_outside_port_diagonal_to_tote_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_large})\n'
    )

    # Move to home position
    script += (
        f'    target_pose = p[{config["home_pose"]["x"]:.3f}, '
        f'                    {config["home_pose"]["y"]:.3f}, '
        f'                    {config["home_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_large})\n'
    )

    # signal we're entering bin
    script += (
        '    # Signal robot in bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 1)\n'
    )

    # Move to bin center
    script += (
        f'    target_pose = p[{config["safe_high_bin_center_pose"]["x"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["y"]:.3f}, '
        f'                    {config["safe_high_bin_center_pose"]["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel}, r={blend_medium})\n'
    )
    
    # Initial approach motion
    approach_z = source_pose["z"] + config["approach_height"]
    script += (
        f'    target_pose = p[{source_pose["x"]:.3f}, '
        f'                    {source_pose["y"]:.3f}, '
        f'                    {approach_z:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel})\n'
    )
    
    # Turn on suction
    script += (
        f'    set_digital_out({vac_pin}, True)\n'
        f'    sleep({vac_start_delay})\n'
    )

    # Descend until good suction detected or limits reached
    floor_limit = config['floor']
    max_depth = source_pose["z"] - config["max_penetration_depth"]
    safe_depth = max(max_depth, floor_limit)

    suction_sensor_enabled = config.get('suction_sensor_enabled', True)
    if suction_sensor_enabled:
        script += (
            f'    # Search for contact with suction feedback\n'
            f'    target_z = {source_pose["z"]:.3f}\n'
            f'    floor_limit = {safe_depth:.3f}\n'
            f'    step_size = {config["search_step_size"]:.4f}\n'
            f'    search_vel = {config["search_velocity"]:.3f}\n'
            f'    \n'
            f'    # Descend until suction achieved or limit reached\n'
            f'    current_z = target_z\n'
            f'    suction_achieved = False\n'
            f'    while current_z > floor_limit and not suction_achieved:\n'
            f'        target_pose = p[{source_pose["x"]:.3f}, '
            f'                        {source_pose["y"]:.3f}, '
            f'                        current_z, '
            f'                        {rx}, {ry}, {rz}]\n'
            f'        movel(target_pose, a={acc}/2, v=search_vel)\n'
            f'        \n'
            f'        # Check for good suction (Tool Digital Input {suction_pin})\n'
            f'        if get_tool_digital_in({suction_pin}):\n'
            f'            suction_achieved = True\n'
            f'        else:\n'
            f'            current_z = current_z - step_size\n'
            f'        end\n'
            f'    end\n'
            f'    \n'
        )
    else:
        # No suction sensor: move directly to pick point without sensor feedback
        script += (
            f'    # No suction sensor: move directly to pick point\n'
            f'    target_pose = p[{source_pose["x"]:.3f}, '
            f'                    {source_pose["y"]:.3f}, '
            f'                    {source_pose["z"]:.3f}, '
            f'                    {rx}, {ry}, {rz}]\n'
            f'    movel(target_pose, a={acc}/2, v={config["search_velocity"]:.3f})\n'
        )

    # Delay to get good grip
    script += (
        f'    sleep({config["pick_suction_on_get_grip_delay_time"]})\n'
    )

    # Signal movement complete
    script += (
        '    # Signal robot stopped moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 0)\n'
    )
    
    script += (
        'end\n'
        'tote_move_to_bin_to_repick_script()\n'
    )
    return script


# ----------------------------------------------------------------------------------------------
# -dest pose required -later for induction
def generate_robot_arm_move_from_home_to_tote_script(dest_pose: Dict[str, float],
                                                     config: Dict) -> str:
    """Generate URScript for move from home to tote"""
    acc = config.get('max_acc', _DEFAULT_MAX_ACC)
    vel = config.get('max_vel', _DEFAULT_MAX_VEL)
    ori = config.get('default_orientation', {'rx': -3.14159, 'ry': -0.265, 'rz': 0.0})
    rx, ry, rz = ori['rx'], ori['ry'], ori['rz']
    moving_reg = config.get('robot_moving_rtde_register', _DEFAULT_ROBOT_MOVING_REG)
    in_bin_reg = config.get('robot_in_or_over_bin_rtde_register', _DEFAULT_ROBOT_IN_BIN_REG)

    script = (
        'def home_to_tote_script():\n'
        '    # Signal robot moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 1)\n'
        '    # Signal robot in bin via integer register\n'
        f'    write_output_integer_register({in_bin_reg}, 0)\n'
    )
      
    # Move to destination tote point
    script += (
        f'    target_pose = p[{dest_pose["x"]:.3f}, '
        f'                    {dest_pose["y"]:.3f}, '
        f'                    {dest_pose["z"]:.3f}, '
        f'                    {rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel})\n'
    )

     # Signal movement complete
    script += (
        '    # Signal robot stopped moving via integer register\n'
        f'    write_output_integer_register({moving_reg}, 0)\n'
    )

    script += (
        'end\n'
        'home_to_tote_script()\n'
    )
    return script


# ----------------------------------------------------------------------------------------------
def generate_robot_jog_relative_script(target_pose: Dict[str, float], config: Optional[Dict] = None) -> str:
    """Generate URScript for a simple movel to an absolute pose. No safety checks."""
    if config is None:
        config = {}
    acc = config.get('urscript_jog_acc', 0.5)
    vel = config.get('urscript_jog_vel', 0.25)
    moving_reg = config.get('robot_moving_rtde_register', _DEFAULT_ROBOT_MOVING_REG)
    rx, ry, rz = target_pose['rx'], target_pose['ry'], target_pose['rz']

    script = (
        'def jog_relative_script():\n'
        f'    write_output_integer_register({moving_reg}, 1)\n'
        f'    target_pose = p[{target_pose["x"]:.4f}, '
        f'{target_pose["y"]:.4f}, '
        f'{target_pose["z"]:.4f}, '
        f'{rx}, {ry}, {rz}]\n'
        f'    movel(target_pose, a={acc}, v={vel})\n'
        f'    write_output_integer_register({moving_reg}, 0)\n'
        'end\n'
        'jog_relative_script()\n'
    )
    return script

