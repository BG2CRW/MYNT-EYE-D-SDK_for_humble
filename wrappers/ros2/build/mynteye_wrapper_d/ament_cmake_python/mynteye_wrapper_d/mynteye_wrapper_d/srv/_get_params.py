# generated from rosidl_generator_py/resource/_idl.py.em
# with input from mynteye_wrapper_d:srv/GetParams.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_GetParams_Request(type):
    """Metaclass of message 'GetParams_Request'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
        'IMG_INTRINSICS': 0,
        'IMG_EXTRINSICS_RTOL': 1,
        'IMU_INTRINSICS': 2,
        'IMU_EXTRINSICS': 3,
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('mynteye_wrapper_d')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'mynteye_wrapper_d.srv.GetParams_Request')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__srv__get_params__request
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__srv__get_params__request
            cls._CONVERT_TO_PY = module.convert_to_py_msg__srv__get_params__request
            cls._TYPE_SUPPORT = module.type_support_msg__srv__get_params__request
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__srv__get_params__request

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
            'IMG_INTRINSICS': cls.__constants['IMG_INTRINSICS'],
            'IMG_EXTRINSICS_RTOL': cls.__constants['IMG_EXTRINSICS_RTOL'],
            'IMU_INTRINSICS': cls.__constants['IMU_INTRINSICS'],
            'IMU_EXTRINSICS': cls.__constants['IMU_EXTRINSICS'],
        }

    @property
    def IMG_INTRINSICS(self):
        """Message constant 'IMG_INTRINSICS'."""
        return Metaclass_GetParams_Request.__constants['IMG_INTRINSICS']

    @property
    def IMG_EXTRINSICS_RTOL(self):
        """Message constant 'IMG_EXTRINSICS_RTOL'."""
        return Metaclass_GetParams_Request.__constants['IMG_EXTRINSICS_RTOL']

    @property
    def IMU_INTRINSICS(self):
        """Message constant 'IMU_INTRINSICS'."""
        return Metaclass_GetParams_Request.__constants['IMU_INTRINSICS']

    @property
    def IMU_EXTRINSICS(self):
        """Message constant 'IMU_EXTRINSICS'."""
        return Metaclass_GetParams_Request.__constants['IMU_EXTRINSICS']


class GetParams_Request(metaclass=Metaclass_GetParams_Request):
    """
    Message class 'GetParams_Request'.

    Constants:
      IMG_INTRINSICS
      IMG_EXTRINSICS_RTOL
      IMU_INTRINSICS
      IMU_EXTRINSICS
    """

    __slots__ = [
        '_key',
    ]

    _fields_and_field_types = {
        'key': 'uint32',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('uint32'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.key = kwargs.get('key', int())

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
        if self.key != other.key:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def key(self):
        """Message field 'key'."""
        return self._key

    @key.setter
    def key(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'key' field must be of type 'int'"
            assert value >= 0 and value < 4294967296, \
                "The 'key' field must be an unsigned integer in [0, 4294967295]"
        self._key = value


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_GetParams_Response(type):
    """Metaclass of message 'GetParams_Response'."""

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
            module = import_type_support('mynteye_wrapper_d')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'mynteye_wrapper_d.srv.GetParams_Response')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__srv__get_params__response
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__srv__get_params__response
            cls._CONVERT_TO_PY = module.convert_to_py_msg__srv__get_params__response
            cls._TYPE_SUPPORT = module.type_support_msg__srv__get_params__response
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__srv__get_params__response

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class GetParams_Response(metaclass=Metaclass_GetParams_Response):
    """Message class 'GetParams_Response'."""

    __slots__ = [
        '_value',
    ]

    _fields_and_field_types = {
        'value': 'string',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.value = kwargs.get('value', str())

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
        if self.value != other.value:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def value(self):
        """Message field 'value'."""
        return self._value

    @value.setter
    def value(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'value' field must be of type 'str'"
        self._value = value


class Metaclass_GetParams(type):
    """Metaclass of service 'GetParams'."""

    _TYPE_SUPPORT = None

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('mynteye_wrapper_d')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'mynteye_wrapper_d.srv.GetParams')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._TYPE_SUPPORT = module.type_support_srv__srv__get_params

            from mynteye_wrapper_d.srv import _get_params
            if _get_params.Metaclass_GetParams_Request._TYPE_SUPPORT is None:
                _get_params.Metaclass_GetParams_Request.__import_type_support__()
            if _get_params.Metaclass_GetParams_Response._TYPE_SUPPORT is None:
                _get_params.Metaclass_GetParams_Response.__import_type_support__()


class GetParams(metaclass=Metaclass_GetParams):
    from mynteye_wrapper_d.srv._get_params import GetParams_Request as Request
    from mynteye_wrapper_d.srv._get_params import GetParams_Response as Response

    def __init__(self):
        raise NotImplementedError('Service classes can not be instantiated')
