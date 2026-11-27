# generated from rosidl_generator_py/resource/_idl.py.em
# with input from go2_msgs:msg/TaskCmd.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_TaskCmd(type):
    """Metaclass of message 'TaskCmd'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
        'COLLECT': 'collect',
        'RUN_ONCE': 'run_once',
        'RUN_LOOP': 'run_loop',
        'UNDO': 'undo',
        'CLEAR': 'clear',
        'CANCEL': 'cancel',
        'SAVE': 'save',
        'LOAD': 'load',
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
                'go2_msgs.msg.TaskCmd')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__task_cmd
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__task_cmd
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__task_cmd
            cls._TYPE_SUPPORT = module.type_support_msg__msg__task_cmd
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__task_cmd

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
            'COLLECT': cls.__constants['COLLECT'],
            'RUN_ONCE': cls.__constants['RUN_ONCE'],
            'RUN_LOOP': cls.__constants['RUN_LOOP'],
            'UNDO': cls.__constants['UNDO'],
            'CLEAR': cls.__constants['CLEAR'],
            'CANCEL': cls.__constants['CANCEL'],
            'SAVE': cls.__constants['SAVE'],
            'LOAD': cls.__constants['LOAD'],
        }

    @property
    def COLLECT(self):
        """Message constant 'COLLECT'."""
        return Metaclass_TaskCmd.__constants['COLLECT']

    @property
    def RUN_ONCE(self):
        """Message constant 'RUN_ONCE'."""
        return Metaclass_TaskCmd.__constants['RUN_ONCE']

    @property
    def RUN_LOOP(self):
        """Message constant 'RUN_LOOP'."""
        return Metaclass_TaskCmd.__constants['RUN_LOOP']

    @property
    def UNDO(self):
        """Message constant 'UNDO'."""
        return Metaclass_TaskCmd.__constants['UNDO']

    @property
    def CLEAR(self):
        """Message constant 'CLEAR'."""
        return Metaclass_TaskCmd.__constants['CLEAR']

    @property
    def CANCEL(self):
        """Message constant 'CANCEL'."""
        return Metaclass_TaskCmd.__constants['CANCEL']

    @property
    def SAVE(self):
        """Message constant 'SAVE'."""
        return Metaclass_TaskCmd.__constants['SAVE']

    @property
    def LOAD(self):
        """Message constant 'LOAD'."""
        return Metaclass_TaskCmd.__constants['LOAD']


class TaskCmd(metaclass=Metaclass_TaskCmd):
    """
    Message class 'TaskCmd'.

    Constants:
      COLLECT
      RUN_ONCE
      RUN_LOOP
      UNDO
      CLEAR
      CANCEL
      SAVE
      LOAD
    """

    __slots__ = [
        '_header',
        '_command',
        '_arg',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'command': 'string',
        'arg': 'string',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.command = kwargs.get('command', str())
        self.arg = kwargs.get('arg', str())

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
        if self.command != other.command:
            return False
        if self.arg != other.arg:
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
    def command(self):
        """Message field 'command'."""
        return self._command

    @command.setter
    def command(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'command' field must be of type 'str'"
        self._command = value

    @builtins.property
    def arg(self):
        """Message field 'arg'."""
        return self._arg

    @arg.setter
    def arg(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'arg' field must be of type 'str'"
        self._arg = value
