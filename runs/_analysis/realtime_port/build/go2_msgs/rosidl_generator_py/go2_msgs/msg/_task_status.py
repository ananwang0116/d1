# generated from rosidl_generator_py/resource/_idl.py.em
# with input from go2_msgs:msg/TaskStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_TaskStatus(type):
    """Metaclass of message 'TaskStatus'."""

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
                'go2_msgs.msg.TaskStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__task_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__task_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__task_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__task_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__task_status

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


class TaskStatus(metaclass=Metaclass_TaskStatus):
    """Message class 'TaskStatus'."""

    __slots__ = [
        '_header',
        '_mission',
        '_mode',
        '_waypoint_index',
        '_waypoint_count',
        '_waypoint_state',
        '_budget_used_s',
        '_tries',
        '_remaining_m',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'mission': 'string',
        'mode': 'string',
        'waypoint_index': 'int32',
        'waypoint_count': 'int32',
        'waypoint_state': 'string',
        'budget_used_s': 'double',
        'tries': 'int32',
        'remaining_m': 'double',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.mission = kwargs.get('mission', str())
        self.mode = kwargs.get('mode', str())
        self.waypoint_index = kwargs.get('waypoint_index', int())
        self.waypoint_count = kwargs.get('waypoint_count', int())
        self.waypoint_state = kwargs.get('waypoint_state', str())
        self.budget_used_s = kwargs.get('budget_used_s', float())
        self.tries = kwargs.get('tries', int())
        self.remaining_m = kwargs.get('remaining_m', float())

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
        if self.mission != other.mission:
            return False
        if self.mode != other.mode:
            return False
        if self.waypoint_index != other.waypoint_index:
            return False
        if self.waypoint_count != other.waypoint_count:
            return False
        if self.waypoint_state != other.waypoint_state:
            return False
        if self.budget_used_s != other.budget_used_s:
            return False
        if self.tries != other.tries:
            return False
        if self.remaining_m != other.remaining_m:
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
    def mission(self):
        """Message field 'mission'."""
        return self._mission

    @mission.setter
    def mission(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'mission' field must be of type 'str'"
        self._mission = value

    @builtins.property
    def mode(self):
        """Message field 'mode'."""
        return self._mode

    @mode.setter
    def mode(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'mode' field must be of type 'str'"
        self._mode = value

    @builtins.property
    def waypoint_index(self):
        """Message field 'waypoint_index'."""
        return self._waypoint_index

    @waypoint_index.setter
    def waypoint_index(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'waypoint_index' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'waypoint_index' field must be an integer in [-2147483648, 2147483647]"
        self._waypoint_index = value

    @builtins.property
    def waypoint_count(self):
        """Message field 'waypoint_count'."""
        return self._waypoint_count

    @waypoint_count.setter
    def waypoint_count(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'waypoint_count' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'waypoint_count' field must be an integer in [-2147483648, 2147483647]"
        self._waypoint_count = value

    @builtins.property
    def waypoint_state(self):
        """Message field 'waypoint_state'."""
        return self._waypoint_state

    @waypoint_state.setter
    def waypoint_state(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'waypoint_state' field must be of type 'str'"
        self._waypoint_state = value

    @builtins.property
    def budget_used_s(self):
        """Message field 'budget_used_s'."""
        return self._budget_used_s

    @budget_used_s.setter
    def budget_used_s(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'budget_used_s' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'budget_used_s' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._budget_used_s = value

    @builtins.property
    def tries(self):
        """Message field 'tries'."""
        return self._tries

    @tries.setter
    def tries(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'tries' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'tries' field must be an integer in [-2147483648, 2147483647]"
        self._tries = value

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
