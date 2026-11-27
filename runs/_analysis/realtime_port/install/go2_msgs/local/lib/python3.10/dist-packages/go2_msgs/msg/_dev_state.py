# generated from rosidl_generator_py/resource/_idl.py.em
# with input from go2_msgs:msg/DevState.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

# Member 'position_m'
# Member 'velocity_mps'
# Member 'foot_force'
import numpy  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_DevState(type):
    """Metaclass of message 'DevState'."""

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
                'go2_msgs.msg.DevState')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__dev_state
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__dev_state
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__dev_state
            cls._TYPE_SUPPORT = module.type_support_msg__msg__dev_state
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__dev_state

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


class DevState(metaclass=Metaclass_DevState):
    """Message class 'DevState'."""

    __slots__ = [
        '_header',
        '_error_code',
        '_state_age_s',
        '_fault',
        '_fault_reason',
        '_battery_v',
        '_max_motor_temp_c',
        '_gait_type',
        '_mode',
        '_body_height_m',
        '_position_m',
        '_velocity_mps',
        '_yaw_speed_radps',
        '_roll_rad',
        '_pitch_rad',
        '_yaw_rad',
        '_foot_force',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'error_code': 'int32',
        'state_age_s': 'double',
        'fault': 'boolean',
        'fault_reason': 'string',
        'battery_v': 'double',
        'max_motor_temp_c': 'double',
        'gait_type': 'uint8',
        'mode': 'uint8',
        'body_height_m': 'double',
        'position_m': 'double[3]',
        'velocity_mps': 'double[3]',
        'yaw_speed_radps': 'double',
        'roll_rad': 'double',
        'pitch_rad': 'double',
        'yaw_rad': 'double',
        'foot_force': 'double[4]',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 4),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.error_code = kwargs.get('error_code', int())
        self.state_age_s = kwargs.get('state_age_s', float())
        self.fault = kwargs.get('fault', bool())
        self.fault_reason = kwargs.get('fault_reason', str())
        self.battery_v = kwargs.get('battery_v', float())
        self.max_motor_temp_c = kwargs.get('max_motor_temp_c', float())
        self.gait_type = kwargs.get('gait_type', int())
        self.mode = kwargs.get('mode', int())
        self.body_height_m = kwargs.get('body_height_m', float())
        if 'position_m' not in kwargs:
            self.position_m = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.position_m = kwargs.get('position_m')
        if 'velocity_mps' not in kwargs:
            self.velocity_mps = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.velocity_mps = kwargs.get('velocity_mps')
        self.yaw_speed_radps = kwargs.get('yaw_speed_radps', float())
        self.roll_rad = kwargs.get('roll_rad', float())
        self.pitch_rad = kwargs.get('pitch_rad', float())
        self.yaw_rad = kwargs.get('yaw_rad', float())
        if 'foot_force' not in kwargs:
            self.foot_force = numpy.zeros(4, dtype=numpy.float64)
        else:
            self.foot_force = kwargs.get('foot_force')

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
        if self.error_code != other.error_code:
            return False
        if self.state_age_s != other.state_age_s:
            return False
        if self.fault != other.fault:
            return False
        if self.fault_reason != other.fault_reason:
            return False
        if self.battery_v != other.battery_v:
            return False
        if self.max_motor_temp_c != other.max_motor_temp_c:
            return False
        if self.gait_type != other.gait_type:
            return False
        if self.mode != other.mode:
            return False
        if self.body_height_m != other.body_height_m:
            return False
        if any(self.position_m != other.position_m):
            return False
        if any(self.velocity_mps != other.velocity_mps):
            return False
        if self.yaw_speed_radps != other.yaw_speed_radps:
            return False
        if self.roll_rad != other.roll_rad:
            return False
        if self.pitch_rad != other.pitch_rad:
            return False
        if self.yaw_rad != other.yaw_rad:
            return False
        if any(self.foot_force != other.foot_force):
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
    def error_code(self):
        """Message field 'error_code'."""
        return self._error_code

    @error_code.setter
    def error_code(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'error_code' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'error_code' field must be an integer in [-2147483648, 2147483647]"
        self._error_code = value

    @builtins.property
    def state_age_s(self):
        """Message field 'state_age_s'."""
        return self._state_age_s

    @state_age_s.setter
    def state_age_s(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'state_age_s' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'state_age_s' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._state_age_s = value

    @builtins.property
    def fault(self):
        """Message field 'fault'."""
        return self._fault

    @fault.setter
    def fault(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'fault' field must be of type 'bool'"
        self._fault = value

    @builtins.property
    def fault_reason(self):
        """Message field 'fault_reason'."""
        return self._fault_reason

    @fault_reason.setter
    def fault_reason(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'fault_reason' field must be of type 'str'"
        self._fault_reason = value

    @builtins.property
    def battery_v(self):
        """Message field 'battery_v'."""
        return self._battery_v

    @battery_v.setter
    def battery_v(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'battery_v' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'battery_v' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._battery_v = value

    @builtins.property
    def max_motor_temp_c(self):
        """Message field 'max_motor_temp_c'."""
        return self._max_motor_temp_c

    @max_motor_temp_c.setter
    def max_motor_temp_c(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'max_motor_temp_c' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'max_motor_temp_c' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._max_motor_temp_c = value

    @builtins.property
    def gait_type(self):
        """Message field 'gait_type'."""
        return self._gait_type

    @gait_type.setter
    def gait_type(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'gait_type' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'gait_type' field must be an unsigned integer in [0, 255]"
        self._gait_type = value

    @builtins.property
    def mode(self):
        """Message field 'mode'."""
        return self._mode

    @mode.setter
    def mode(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'mode' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'mode' field must be an unsigned integer in [0, 255]"
        self._mode = value

    @builtins.property
    def body_height_m(self):
        """Message field 'body_height_m'."""
        return self._body_height_m

    @body_height_m.setter
    def body_height_m(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'body_height_m' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'body_height_m' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._body_height_m = value

    @builtins.property
    def position_m(self):
        """Message field 'position_m'."""
        return self._position_m

    @position_m.setter
    def position_m(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'position_m' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'position_m' numpy.ndarray() must have a size of 3"
            self._position_m = value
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
                "The 'position_m' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._position_m = numpy.array(value, dtype=numpy.float64)

    @builtins.property
    def velocity_mps(self):
        """Message field 'velocity_mps'."""
        return self._velocity_mps

    @velocity_mps.setter
    def velocity_mps(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'velocity_mps' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'velocity_mps' numpy.ndarray() must have a size of 3"
            self._velocity_mps = value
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
                "The 'velocity_mps' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._velocity_mps = numpy.array(value, dtype=numpy.float64)

    @builtins.property
    def yaw_speed_radps(self):
        """Message field 'yaw_speed_radps'."""
        return self._yaw_speed_radps

    @yaw_speed_radps.setter
    def yaw_speed_radps(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'yaw_speed_radps' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'yaw_speed_radps' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._yaw_speed_radps = value

    @builtins.property
    def roll_rad(self):
        """Message field 'roll_rad'."""
        return self._roll_rad

    @roll_rad.setter
    def roll_rad(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'roll_rad' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'roll_rad' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._roll_rad = value

    @builtins.property
    def pitch_rad(self):
        """Message field 'pitch_rad'."""
        return self._pitch_rad

    @pitch_rad.setter
    def pitch_rad(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'pitch_rad' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'pitch_rad' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._pitch_rad = value

    @builtins.property
    def yaw_rad(self):
        """Message field 'yaw_rad'."""
        return self._yaw_rad

    @yaw_rad.setter
    def yaw_rad(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'yaw_rad' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'yaw_rad' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._yaw_rad = value

    @builtins.property
    def foot_force(self):
        """Message field 'foot_force'."""
        return self._foot_force

    @foot_force.setter
    def foot_force(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'foot_force' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 4, \
                "The 'foot_force' numpy.ndarray() must have a size of 4"
            self._foot_force = value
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
                 len(value) == 4 and
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'foot_force' field must be a set or sequence with length 4 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._foot_force = numpy.array(value, dtype=numpy.float64)
