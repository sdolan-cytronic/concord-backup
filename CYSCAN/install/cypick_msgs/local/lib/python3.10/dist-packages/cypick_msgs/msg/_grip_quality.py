# generated from rosidl_generator_py/resource/_idl.py.em
# with input from cypick_msgs:msg/GripQuality.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_GripQuality(type):
    """Metaclass of message 'GripQuality'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
        'NO_GRIP': 0,
        'PARTIAL_GRIP': 1,
        'GOOD_GRIP': 3,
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
                'cypick_msgs.msg.GripQuality')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__grip_quality
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__grip_quality
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__grip_quality
            cls._TYPE_SUPPORT = module.type_support_msg__msg__grip_quality
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__grip_quality

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
            'NO_GRIP': cls.__constants['NO_GRIP'],
            'PARTIAL_GRIP': cls.__constants['PARTIAL_GRIP'],
            'GOOD_GRIP': cls.__constants['GOOD_GRIP'],
        }

    @property
    def NO_GRIP(self):
        """Message constant 'NO_GRIP'."""
        return Metaclass_GripQuality.__constants['NO_GRIP']

    @property
    def PARTIAL_GRIP(self):
        """Message constant 'PARTIAL_GRIP'."""
        return Metaclass_GripQuality.__constants['PARTIAL_GRIP']

    @property
    def GOOD_GRIP(self):
        """Message constant 'GOOD_GRIP'."""
        return Metaclass_GripQuality.__constants['GOOD_GRIP']


class GripQuality(metaclass=Metaclass_GripQuality):
    """
    Message class 'GripQuality'.

    Constants:
      NO_GRIP
      PARTIAL_GRIP
      GOOD_GRIP
    """

    __slots__ = [
        '_quality',
    ]

    _fields_and_field_types = {
        'quality': 'uint8',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.quality = kwargs.get('quality', int())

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
        if self.quality != other.quality:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def quality(self):
        """Message field 'quality'."""
        return self._quality

    @quality.setter
    def quality(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'quality' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'quality' field must be an unsigned integer in [0, 255]"
        self._quality = value
