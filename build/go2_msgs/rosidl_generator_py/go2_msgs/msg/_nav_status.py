# generated from rosidl_generator_py/resource/_idl.py.em
# with input from go2_msgs:msg/NavStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_NavStatus(type):
    """Metaclass of message 'NavStatus'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
        'IDLE': 0,
        'FOLLOWING': 1,
        'ARRIVED': 2,
        'FAILED': 3,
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
                'go2_msgs.msg.NavStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__nav_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__nav_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__nav_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__nav_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__nav_status

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
            'IDLE': cls.__constants['IDLE'],
            'FOLLOWING': cls.__constants['FOLLOWING'],
            'ARRIVED': cls.__constants['ARRIVED'],
            'FAILED': cls.__constants['FAILED'],
        }

    @property
    def IDLE(self):
        """Message constant 'IDLE'."""
        return Metaclass_NavStatus.__constants['IDLE']

    @property
    def FOLLOWING(self):
        """Message constant 'FOLLOWING'."""
        return Metaclass_NavStatus.__constants['FOLLOWING']

    @property
    def ARRIVED(self):
        """Message constant 'ARRIVED'."""
        return Metaclass_NavStatus.__constants['ARRIVED']

    @property
    def FAILED(self):
        """Message constant 'FAILED'."""
        return Metaclass_NavStatus.__constants['FAILED']


class NavStatus(metaclass=Metaclass_NavStatus):
    """
    Message class 'NavStatus'.

    Constants:
      IDLE
      FOLLOWING
      ARRIVED
      FAILED
    """

    __slots__ = [
        '_header',
        '_id',
        '_state',
        '_reason',
        '_remaining_m',
        '_clearance_m',
        '_plan_age_s',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'id': 'string',
        'state': 'uint8',
        'reason': 'string',
        'remaining_m': 'double',
        'clearance_m': 'double',
        'plan_age_s': 'double',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.id = kwargs.get('id', str())
        self.state = kwargs.get('state', int())
        self.reason = kwargs.get('reason', str())
        self.remaining_m = kwargs.get('remaining_m', float())
        self.clearance_m = kwargs.get('clearance_m', float())
        self.plan_age_s = kwargs.get('plan_age_s', float())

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
        if self.id != other.id:
            return False
        if self.state != other.state:
            return False
        if self.reason != other.reason:
            return False
        if self.remaining_m != other.remaining_m:
            return False
        if self.clearance_m != other.clearance_m:
            return False
        if self.plan_age_s != other.plan_age_s:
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

    @builtins.property  # noqa: A003
    def id(self):  # noqa: A003
        """Message field 'id'."""
        return self._id

    @id.setter  # noqa: A003
    def id(self, value):  # noqa: A003
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'id' field must be of type 'str'"
        self._id = value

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
    def remaining_m(self):
        """Message field 'remaining_m'."""
        return self._remaining_m

    @remaining_m.setter
    def remaining_m(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'remaining_m' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'remaining_m' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._remaining_m = value

    @builtins.property
    def clearance_m(self):
        """Message field 'clearance_m'."""
        return self._clearance_m

    @clearance_m.setter
    def clearance_m(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'clearance_m' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'clearance_m' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._clearance_m = value

    @builtins.property
    def plan_age_s(self):
        """Message field 'plan_age_s'."""
        return self._plan_age_s

    @plan_age_s.setter
    def plan_age_s(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'plan_age_s' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'plan_age_s' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._plan_age_s = value
