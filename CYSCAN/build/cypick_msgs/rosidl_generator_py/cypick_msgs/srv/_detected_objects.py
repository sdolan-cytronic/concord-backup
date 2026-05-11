# generated from rosidl_generator_py/resource/_idl.py.em
# with input from cypick_msgs:srv/DetectedObjects.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_DetectedObjects_Request(type):
    """Metaclass of message 'DetectedObjects_Request'."""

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
                'cypick_msgs.srv.DetectedObjects_Request')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__srv__detected_objects__request
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__srv__detected_objects__request
            cls._CONVERT_TO_PY = module.convert_to_py_msg__srv__detected_objects__request
            cls._TYPE_SUPPORT = module.type_support_msg__srv__detected_objects__request
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__srv__detected_objects__request

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class DetectedObjects_Request(metaclass=Metaclass_DetectedObjects_Request):
    """Message class 'DetectedObjects_Request'."""

    __slots__ = [
        '_expected_width',
        '_expected_length',
        '_tolerance_pct',
        '_units',
    ]

    _fields_and_field_types = {
        'expected_width': 'float',
        'expected_length': 'float',
        'tolerance_pct': 'float',
        'units': 'string',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.expected_width = kwargs.get('expected_width', float())
        self.expected_length = kwargs.get('expected_length', float())
        self.tolerance_pct = kwargs.get('tolerance_pct', float())
        self.units = kwargs.get('units', str())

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
        if self.expected_width != other.expected_width:
            return False
        if self.expected_length != other.expected_length:
            return False
        if self.tolerance_pct != other.tolerance_pct:
            return False
        if self.units != other.units:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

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


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_DetectedObjects_Response(type):
    """Metaclass of message 'DetectedObjects_Response'."""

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
                'cypick_msgs.srv.DetectedObjects_Response')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__srv__detected_objects__response
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__srv__detected_objects__response
            cls._CONVERT_TO_PY = module.convert_to_py_msg__srv__detected_objects__response
            cls._TYPE_SUPPORT = module.type_support_msg__srv__detected_objects__response
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__srv__detected_objects__response

            from cypick_msgs.msg import Detection
            if Detection.__class__._TYPE_SUPPORT is None:
                Detection.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class DetectedObjects_Response(metaclass=Metaclass_DetectedObjects_Response):
    """Message class 'DetectedObjects_Response'."""

    __slots__ = [
        '_success',
        '_message',
        '_detections',
    ]

    _fields_and_field_types = {
        'success': 'boolean',
        'message': 'string',
        'detections': 'sequence<cypick_msgs/Detection>',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['cypick_msgs', 'msg'], 'Detection')),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.success = kwargs.get('success', bool())
        self.message = kwargs.get('message', str())
        self.detections = kwargs.get('detections', [])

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
        if self.detections != other.detections:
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

    @builtins.property
    def detections(self):
        """Message field 'detections'."""
        return self._detections

    @detections.setter
    def detections(self, value):
        if __debug__:
            from cypick_msgs.msg import Detection
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, Detection) for v in value) and
                 True), \
                "The 'detections' field must be a set or sequence and each value of type 'Detection'"
        self._detections = value


class Metaclass_DetectedObjects(type):
    """Metaclass of service 'DetectedObjects'."""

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
                'cypick_msgs.srv.DetectedObjects')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._TYPE_SUPPORT = module.type_support_srv__srv__detected_objects

            from cypick_msgs.srv import _detected_objects
            if _detected_objects.Metaclass_DetectedObjects_Request._TYPE_SUPPORT is None:
                _detected_objects.Metaclass_DetectedObjects_Request.__import_type_support__()
            if _detected_objects.Metaclass_DetectedObjects_Response._TYPE_SUPPORT is None:
                _detected_objects.Metaclass_DetectedObjects_Response.__import_type_support__()


class DetectedObjects(metaclass=Metaclass_DetectedObjects):
    from cypick_msgs.srv._detected_objects import DetectedObjects_Request as Request
    from cypick_msgs.srv._detected_objects import DetectedObjects_Response as Response

    def __init__(self):
        raise NotImplementedError('Service classes can not be instantiated')
