# generated from rosidl_generator_py/resource/_idl.py.em
# with input from cypick_msgs:srv/LineItem.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_LineItem_Request(type):
    """Metaclass of message 'LineItem_Request'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('cypick_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'cypick_msgs.srv.LineItem_Request')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__srv__line_item__request
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__srv__line_item__request
            cls._CONVERT_TO_PY = module.convert_to_py_msg__srv__line_item__request
            cls._TYPE_SUPPORT = module.type_support_msg__srv__line_item__request
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__srv__line_item__request

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class LineItem_Request(metaclass=Metaclass_LineItem_Request):
    """Message class 'LineItem_Request'."""

    __slots__ = [
        '_sku',
        '_quantity',
        '_pick_current',
        '_pick_total',
        '_expected_width',
        '_expected_length',
        '_units',
        '_tolerance_pct',
        '_zpl_data_base64',
        '_autobagger_mode',
    ]

    _fields_and_field_types = {
        'sku': 'string',
        'quantity': 'int32',
        'pick_current': 'int32',
        'pick_total': 'int32',
        'expected_width': 'float',
        'expected_length': 'float',
        'units': 'string',
        'tolerance_pct': 'float',
        'zpl_data_base64': 'string',
        'autobagger_mode': 'boolean',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.sku = kwargs.get('sku', str())
        self.quantity = kwargs.get('quantity', int())
        self.pick_current = kwargs.get('pick_current', int())
        self.pick_total = kwargs.get('pick_total', int())
        self.expected_width = kwargs.get('expected_width', float())
        self.expected_length = kwargs.get('expected_length', float())
        self.units = kwargs.get('units', str())
        self.tolerance_pct = kwargs.get('tolerance_pct', float())
        self.zpl_data_base64 = kwargs.get('zpl_data_base64', str())
        self.autobagger_mode = kwargs.get('autobagger_mode', bool())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.sku != other.sku:
            return False
        if self.quantity != other.quantity:
            return False
        if self.pick_current != other.pick_current:
            return False
        if self.pick_total != other.pick_total:
            return False
        if self.expected_width != other.expected_width:
            return False
        if self.expected_length != other.expected_length:
            return False
        if self.units != other.units:
            return False
        if self.tolerance_pct != other.tolerance_pct:
            return False
        if self.zpl_data_base64 != other.zpl_data_base64:
            return False
        if self.autobagger_mode != other.autobagger_mode:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def sku(self):
        """Message field 'sku'."""
        return self._sku

    @sku.setter
    def sku(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'sku' field must be of type 'str'"
        self._sku = value

    @builtins.property
    def quantity(self):
        """Message field 'quantity'."""
        return self._quantity

    @quantity.setter
    def quantity(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'quantity' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'quantity' field must be an integer in [-2147483648, 2147483647]"
        self._quantity = value

    @builtins.property
    def pick_current(self):
        """Message field 'pick_current'."""
        return self._pick_current

    @pick_current.setter
    def pick_current(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'pick_current' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'pick_current' field must be an integer in [-2147483648, 2147483647]"
        self._pick_current = value

    @builtins.property
    def pick_total(self):
        """Message field 'pick_total'."""
        return self._pick_total

    @pick_total.setter
    def pick_total(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'pick_total' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'pick_total' field must be an integer in [-2147483648, 2147483647]"
        self._pick_total = value

    @builtins.property
    def expected_width(self):
        """Message field 'expected_width'."""
        return self._expected_width

    @expected_width.setter
    def expected_width(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'expected_width' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'expected_width' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._expected_width = value

    @builtins.property
    def expected_length(self):
        """Message field 'expected_length'."""
        return self._expected_length

    @expected_length.setter
    def expected_length(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'expected_length' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'expected_length' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._expected_length = value

    @builtins.property
    def units(self):
        """Message field 'units'."""
        return self._units

    @units.setter
    def units(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'units' field must be of type 'str'"
        self._units = value

    @builtins.property
    def tolerance_pct(self):
        """Message field 'tolerance_pct'."""
        return self._tolerance_pct

    @tolerance_pct.setter
    def tolerance_pct(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'tolerance_pct' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'tolerance_pct' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._tolerance_pct = value

    @builtins.property
    def zpl_data_base64(self):
        """Message field 'zpl_data_base64'."""
        return self._zpl_data_base64

    @zpl_data_base64.setter
    def zpl_data_base64(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'zpl_data_base64' field must be of type 'str'"
        self._zpl_data_base64 = value

    @builtins.property
    def autobagger_mode(self):
        """Message field 'autobagger_mode'."""
        return self._autobagger_mode

    @autobagger_mode.setter
    def autobagger_mode(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'autobagger_mode' field must be of type 'bool'"
        self._autobagger_mode = value


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_LineItem_Response(type):
    """Metaclass of message 'LineItem_Response'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('cypick_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'cypick_msgs.srv.LineItem_Response')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__srv__line_item__response
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__srv__line_item__response
            cls._CONVERT_TO_PY = module.convert_to_py_msg__srv__line_item__response
            cls._TYPE_SUPPORT = module.type_support_msg__srv__line_item__response
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__srv__line_item__response

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class LineItem_Response(metaclass=Metaclass_LineItem_Response):
    """Message class 'LineItem_Response'."""

    __slots__ = [
        '_success',
        '_message',
    ]

    _fields_and_field_types = {
        'success': 'boolean',
        'message': 'string',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.success = kwargs.get('success', bool())
        self.message = kwargs.get('message', str())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.success != other.success:
            return False
        if self.message != other.message:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def success(self):
        """Message field 'success'."""
        return self._success

    @success.setter
    def success(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'success' field must be of type 'bool'"
        self._success = value

    @builtins.property
    def message(self):
        """Message field 'message'."""
        return self._message

    @message.setter
    def message(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'message' field must be of type 'str'"
        self._message = value


class Metaclass_LineItem(type):
    """Metaclass of service 'LineItem'."""

    _TYPE_SUPPORT = None

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('cypick_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'cypick_msgs.srv.LineItem')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._TYPE_SUPPORT = module.type_support_srv__srv__line_item

            from cypick_msgs.srv import _line_item
            if _line_item.Metaclass_LineItem_Request._TYPE_SUPPORT is None:
                _line_item.Metaclass_LineItem_Request.__import_type_support__()
            if _line_item.Metaclass_LineItem_Response._TYPE_SUPPORT is None:
                _line_item.Metaclass_LineItem_Response.__import_type_support__()


class LineItem(metaclass=Metaclass_LineItem):
    from cypick_msgs.srv._line_item import LineItem_Request as Request
    from cypick_msgs.srv._line_item import LineItem_Response as Response

    def __init__(self):
        raise NotImplementedError('Service classes can not be instantiated')
