# generated from rosidl_generator_py/resource/_idl.py.em
# with input from cypick_msgs:msg/Detection.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_Detection(type):
    """Metaclass of message 'Detection'."""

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
                'cypick_msgs.msg.Detection')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__detection
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__detection
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__detection
            cls._TYPE_SUPPORT = module.type_support_msg__msg__detection
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__detection

            from geometry_msgs.msg import Pose
            if Pose.__class__._TYPE_SUPPORT is None:
                Pose.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class Detection(metaclass=Metaclass_Detection):
    """Message class 'Detection'."""

    __slots__ = [
        '_class_id',
        '_confidence',
        '_rect_x',
        '_rect_y',
        '_rect_width',
        '_rect_height',
        '_center_x',
        '_center_y',
        '_depth',
        '_flatness_score',
        '_normal_score',
        '_base_x',
        '_base_y',
        '_base_z',
        '_physical_width',
        '_physical_height',
        '_pose',
    ]

    _fields_and_field_types = {
        'class_id': 'string',
        'confidence': 'float',
        'rect_x': 'int32',
        'rect_y': 'int32',
        'rect_width': 'int32',
        'rect_height': 'int32',
        'center_x': 'float',
        'center_y': 'float',
        'depth': 'float',
        'flatness_score': 'float',
        'normal_score': 'float',
        'base_x': 'float',
        'base_y': 'float',
        'base_z': 'float',
        'physical_width': 'float',
        'physical_height': 'float',
        'pose': 'geometry_msgs/Pose',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['geometry_msgs', 'msg'], 'Pose'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.class_id = kwargs.get('class_id', str())
        self.confidence = kwargs.get('confidence', float())
        self.rect_x = kwargs.get('rect_x', int())
        self.rect_y = kwargs.get('rect_y', int())
        self.rect_width = kwargs.get('rect_width', int())
        self.rect_height = kwargs.get('rect_height', int())
        self.center_x = kwargs.get('center_x', float())
        self.center_y = kwargs.get('center_y', float())
        self.depth = kwargs.get('depth', float())
        self.flatness_score = kwargs.get('flatness_score', float())
        self.normal_score = kwargs.get('normal_score', float())
        self.base_x = kwargs.get('base_x', float())
        self.base_y = kwargs.get('base_y', float())
        self.base_z = kwargs.get('base_z', float())
        self.physical_width = kwargs.get('physical_width', float())
        self.physical_height = kwargs.get('physical_height', float())
        from geometry_msgs.msg import Pose
        self.pose = kwargs.get('pose', Pose())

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
        if self.class_id != other.class_id:
            return False
        if self.confidence != other.confidence:
            return False
        if self.rect_x != other.rect_x:
            return False
        if self.rect_y != other.rect_y:
            return False
        if self.rect_width != other.rect_width:
            return False
        if self.rect_height != other.rect_height:
            return False
        if self.center_x != other.center_x:
            return False
        if self.center_y != other.center_y:
            return False
        if self.depth != other.depth:
            return False
        if self.flatness_score != other.flatness_score:
            return False
        if self.normal_score != other.normal_score:
            return False
        if self.base_x != other.base_x:
            return False
        if self.base_y != other.base_y:
            return False
        if self.base_z != other.base_z:
            return False
        if self.physical_width != other.physical_width:
            return False
        if self.physical_height != other.physical_height:
            return False
        if self.pose != other.pose:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def class_id(self):
        """Message field 'class_id'."""
        return self._class_id

    @class_id.setter
    def class_id(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'class_id' field must be of type 'str'"
        self._class_id = value

    @builtins.property
    def confidence(self):
        """Message field 'confidence'."""
        return self._confidence

    @confidence.setter
    def confidence(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'confidence' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'confidence' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._confidence = value

    @builtins.property
    def rect_x(self):
        """Message field 'rect_x'."""
        return self._rect_x

    @rect_x.setter
    def rect_x(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'rect_x' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'rect_x' field must be an integer in [-2147483648, 2147483647]"
        self._rect_x = value

    @builtins.property
    def rect_y(self):
        """Message field 'rect_y'."""
        return self._rect_y

    @rect_y.setter
    def rect_y(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'rect_y' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'rect_y' field must be an integer in [-2147483648, 2147483647]"
        self._rect_y = value

    @builtins.property
    def rect_width(self):
        """Message field 'rect_width'."""
        return self._rect_width

    @rect_width.setter
    def rect_width(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'rect_width' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'rect_width' field must be an integer in [-2147483648, 2147483647]"
        self._rect_width = value

    @builtins.property
    def rect_height(self):
        """Message field 'rect_height'."""
        return self._rect_height

    @rect_height.setter
    def rect_height(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'rect_height' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'rect_height' field must be an integer in [-2147483648, 2147483647]"
        self._rect_height = value

    @builtins.property
    def center_x(self):
        """Message field 'center_x'."""
        return self._center_x

    @center_x.setter
    def center_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'center_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'center_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._center_x = value

    @builtins.property
    def center_y(self):
        """Message field 'center_y'."""
        return self._center_y

    @center_y.setter
    def center_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'center_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'center_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._center_y = value

    @builtins.property
    def depth(self):
        """Message field 'depth'."""
        return self._depth

    @depth.setter
    def depth(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'depth' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'depth' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._depth = value

    @builtins.property
    def flatness_score(self):
        """Message field 'flatness_score'."""
        return self._flatness_score

    @flatness_score.setter
    def flatness_score(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'flatness_score' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'flatness_score' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._flatness_score = value

    @builtins.property
    def normal_score(self):
        """Message field 'normal_score'."""
        return self._normal_score

    @normal_score.setter
    def normal_score(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'normal_score' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'normal_score' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._normal_score = value

    @builtins.property
    def base_x(self):
        """Message field 'base_x'."""
        return self._base_x

    @base_x.setter
    def base_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'base_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'base_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._base_x = value

    @builtins.property
    def base_y(self):
        """Message field 'base_y'."""
        return self._base_y

    @base_y.setter
    def base_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'base_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'base_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._base_y = value

    @builtins.property
    def base_z(self):
        """Message field 'base_z'."""
        return self._base_z

    @base_z.setter
    def base_z(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'base_z' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'base_z' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._base_z = value

    @builtins.property
    def physical_width(self):
        """Message field 'physical_width'."""
        return self._physical_width

    @physical_width.setter
    def physical_width(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'physical_width' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'physical_width' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._physical_width = value

    @builtins.property
    def physical_height(self):
        """Message field 'physical_height'."""
        return self._physical_height

    @physical_height.setter
    def physical_height(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'physical_height' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'physical_height' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._physical_height = value

    @builtins.property
    def pose(self):
        """Message field 'pose'."""
        return self._pose

    @pose.setter
    def pose(self, value):
        if __debug__:
            from geometry_msgs.msg import Pose
            assert \
                isinstance(value, Pose), \
                "The 'pose' field must be a sub message of type 'Pose'"
        self._pose = value
