# generated from rosidl_generator_py/resource/_idl.py.em
# with input from go2_msgs:msg/LocStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_LocStatus(type):
    """Metaclass of message 'LocStatus'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
        'OK': 0,
        'DEGRADED': 1,
        'LOST': 2,
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('go2_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'go2_msgs.msg.LocStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__loc_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__loc_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__loc_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__loc_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__loc_status

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
            'OK': cls.__constants['OK'],
            'DEGRADED': cls.__constants['DEGRADED'],
            'LOST': cls.__constants['LOST'],
        }

    @property
    def OK(self):
        """Message constant 'OK'."""
        return Metaclass_LocStatus.__constants['OK']

    @property
    def DEGRADED(self):
        """Message constant 'DEGRADED'."""
        return Metaclass_LocStatus.__constants['DEGRADED']

    @property
    def LOST(self):
        """Message constant 'LOST'."""
        return Metaclass_LocStatus.__constants['LOST']


class LocStatus(metaclass=Metaclass_LocStatus):
    """
    Message class 'LocStatus'.

    Constants:
      OK
      DEGRADED
      LOST
    """

    __slots__ = [
        '_header',
        '_state',
        '_reason',
        '_kilo_age_s',
        '_map_score',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'state': 'uint8',
        'reason': 'string',
        'kilo_age_s': 'double',
        'map_score': 'double',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.state = kwargs.get('state', int())
        self.reason = kwargs.get('reason', str())
        self.kilo_age_s = kwargs.get('kilo_age_s', float())
        self.map_score = kwargs.get('map_score', float())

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
        if self.header != other.header:
            return False
        if self.state != other.state:
            return False
        if self.reason != other.reason:
            return False
        if self.kilo_age_s != other.kilo_age_s:
            return False
        if self.map_score != other.map_score:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def header(self):
        """Message field 'header'."""
        return self._header

    @header.setter
    def header(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header' field must be a sub message of type 'Header'"
        self._header = value

    @builtins.property
    def state(self):
        """Message field 'state'."""
        return self._state

    @state.setter
    def state(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'state' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'state' field must be an unsigned integer in [0, 255]"
        self._state = value

    @builtins.property
    def reason(self):
        """Message field 'reason'."""
        return self._reason

    @reason.setter
    def reason(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'reason' field must be of type 'str'"
        self._reason = value

    @builtins.property
    def kilo_age_s(self):
        """Message field 'kilo_age_s'."""
        return self._kilo_age_s

    @kilo_age_s.setter
    def kilo_age_s(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'kilo_age_s' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'kilo_age_s' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._kilo_age_s = value

    @builtins.property
    def map_score(self):
        """Message field 'map_score'."""
        return self._map_score

    @map_score.setter
    def map_score(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'map_score' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'map_score' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._map_score = value
