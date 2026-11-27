# generated from rosidl_generator_py/resource/_idl.py.em
# with input from go2_msgs:msg/NavGoal.idl
# generated code does not contain a copyright notice


# Import statements for member types

# Member 'path_x'
# Member 'path_y'
import array  # noqa: E402, I100

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_NavGoal(type):
    """Metaclass of message 'NavGoal'."""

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
                'go2_msgs.msg.NavGoal')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__nav_goal
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__nav_goal
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__nav_goal
            cls._TYPE_SUPPORT = module.type_support_msg__msg__nav_goal
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__nav_goal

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


class NavGoal(metaclass=Metaclass_NavGoal):
    """Message class 'NavGoal'."""

    __slots__ = [
        '_header',
        '_id',
        '_active',
        '_x',
        '_y',
        '_radius_m',
        '_speed_pct',
        '_use_yaw',
        '_yaw',
        '_follow_path',
        '_path_x',
        '_path_y',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'id': 'string',
        'active': 'boolean',
        'x': 'double',
        'y': 'double',
        'radius_m': 'double',
        'speed_pct': 'double',
        'use_yaw': 'boolean',
        'yaw': 'double',
        'follow_path': 'boolean',
        'path_x': 'sequence<double>',
        'path_y': 'sequence<double>',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('double')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('double')),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.id = kwargs.get('id', str())
        self.active = kwargs.get('active', bool())
        self.x = kwargs.get('x', float())
        self.y = kwargs.get('y', float())
        self.radius_m = kwargs.get('radius_m', float())
        self.speed_pct = kwargs.get('speed_pct', float())
        self.use_yaw = kwargs.get('use_yaw', bool())
        self.yaw = kwargs.get('yaw', float())
        self.follow_path = kwargs.get('follow_path', bool())
        self.path_x = array.array('d', kwargs.get('path_x', []))
        self.path_y = array.array('d', kwargs.get('path_y', []))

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
        if self.active != other.active:
            return False
        if self.x != other.x:
            return False
        if self.y != other.y:
            return False
        if self.radius_m != other.radius_m:
            return False
        if self.speed_pct != other.speed_pct:
            return False
        if self.use_yaw != other.use_yaw:
            return False
        if self.yaw != other.yaw:
            return False
        if self.follow_path != other.follow_path:
            return False
        if self.path_x != other.path_x:
            return False
        if self.path_y != other.path_y:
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
    def active(self):
        """Message field 'active'."""
        return self._active

    @active.setter
    def active(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'active' field must be of type 'bool'"
        self._active = value

    @builtins.property
    def x(self):
        """Message field 'x'."""
        return self._x

    @x.setter
    def x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'x' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'x' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._x = value

    @builtins.property
    def y(self):
        """Message field 'y'."""
        return self._y

    @y.setter
    def y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'y' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'y' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._y = value

    @builtins.property
    def radius_m(self):
        """Message field 'radius_m'."""
        return self._radius_m

    @radius_m.setter
    def radius_m(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'radius_m' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'radius_m' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._radius_m = value

    @builtins.property
    def speed_pct(self):
        """Message field 'speed_pct'."""
        return self._speed_pct

    @speed_pct.setter
    def speed_pct(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'speed_pct' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'speed_pct' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._speed_pct = value

    @builtins.property
    def use_yaw(self):
        """Message field 'use_yaw'."""
        return self._use_yaw

    @use_yaw.setter
    def use_yaw(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'use_yaw' field must be of type 'bool'"
        self._use_yaw = value

    @builtins.property
    def yaw(self):
        """Message field 'yaw'."""
        return self._yaw

    @yaw.setter
    def yaw(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'yaw' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'yaw' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._yaw = value

    @builtins.property
    def follow_path(self):
        """Message field 'follow_path'."""
        return self._follow_path

    @follow_path.setter
    def follow_path(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'follow_path' field must be of type 'bool'"
        self._follow_path = value

    @builtins.property
    def path_x(self):
        """Message field 'path_x'."""
        return self._path_x

    @path_x.setter
    def path_x(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'd', \
                "The 'path_x' array.array() must have the type code of 'd'"
            self._path_x = value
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
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'path_x' field must be a set or sequence and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._path_x = array.array('d', value)

    @builtins.property
    def path_y(self):
        """Message field 'path_y'."""
        return self._path_y

    @path_y.setter
    def path_y(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'd', \
                "The 'path_y' array.array() must have the type code of 'd'"
            self._path_y = value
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
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'path_y' field must be a set or sequence and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._path_y = array.array('d', value)
