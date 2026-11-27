# generated from rosidl_generator_py/resource/_idl.py.em
# with input from go2_msgs:msg/SafeStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

# Member 'cmd_in'
# Member 'cmd_out'
import numpy  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_SafeStatus(type):
    """Metaclass of message 'SafeStatus'."""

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
            module = import_type_support('go2_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'go2_msgs.msg.SafeStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__safe_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__safe_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__safe_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__safe_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__safe_status

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class SafeStatus(metaclass=Metaclass_SafeStatus):
    """Message class 'SafeStatus'."""

    __slots__ = [
        '_header',
        '_limiting',
        '_direction',
        '_reason',
        '_gap_m',
        '_brake_distance_m',
        '_cmd_in',
        '_cmd_out',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'limiting': 'boolean',
        'direction': 'string',
        'reason': 'string',
        'gap_m': 'double',
        'brake_distance_m': 'double',
        'cmd_in': 'double[3]',
        'cmd_out': 'double[3]',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.limiting = kwargs.get('limiting', bool())
        self.direction = kwargs.get('direction', str())
        self.reason = kwargs.get('reason', str())
        self.gap_m = kwargs.get('gap_m', float())
        self.brake_distance_m = kwargs.get('brake_distance_m', float())
        if 'cmd_in' not in kwargs:
            self.cmd_in = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.cmd_in = kwargs.get('cmd_in')
        if 'cmd_out' not in kwargs:
            self.cmd_out = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.cmd_out = kwargs.get('cmd_out')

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
        if self.limiting != other.limiting:
            return False
        if self.direction != other.direction:
            return False
        if self.reason != other.reason:
            return False
        if self.gap_m != other.gap_m:
            return False
        if self.brake_distance_m != other.brake_distance_m:
            return False
        if any(self.cmd_in != other.cmd_in):
            return False
        if any(self.cmd_out != other.cmd_out):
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
    def limiting(self):
        """Message field 'limiting'."""
        return self._limiting

    @limiting.setter
    def limiting(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'limiting' field must be of type 'bool'"
        self._limiting = value

    @builtins.property
    def direction(self):
        """Message field 'direction'."""
        return self._direction

    @direction.setter
    def direction(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'direction' field must be of type 'str'"
        self._direction = value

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
    def gap_m(self):
        """Message field 'gap_m'."""
        return self._gap_m

    @gap_m.setter
    def gap_m(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'gap_m' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'gap_m' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._gap_m = value

    @builtins.property
    def brake_distance_m(self):
        """Message field 'brake_distance_m'."""
        return self._brake_distance_m

    @brake_distance_m.setter
    def brake_distance_m(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'brake_distance_m' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'brake_distance_m' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._brake_distance_m = value

    @builtins.property
    def cmd_in(self):
        """Message field 'cmd_in'."""
        return self._cmd_in

    @cmd_in.setter
    def cmd_in(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'cmd_in' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'cmd_in' numpy.ndarray() must have a size of 3"
            self._cmd_in = value
            return
        if __debug__:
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
                 len(value) == 3 and
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'cmd_in' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._cmd_in = numpy.array(value, dtype=numpy.float64)

    @builtins.property
    def cmd_out(self):
        """Message field 'cmd_out'."""
        return self._cmd_out

    @cmd_out.setter
    def cmd_out(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'cmd_out' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'cmd_out' numpy.ndarray() must have a size of 3"
            self._cmd_out = value
            return
        if __debug__:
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
                 len(value) == 3 and
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'cmd_out' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._cmd_out = numpy.array(value, dtype=numpy.float64)
