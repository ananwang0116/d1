// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from go2_msgs:msg/DevState.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "go2_msgs/msg/detail/dev_state__struct.h"
#include "go2_msgs/msg/detail/dev_state__functions.h"

#include "rosidl_runtime_c/string.h"
#include "rosidl_runtime_c/string_functions.h"

#include "rosidl_runtime_c/primitives_sequence.h"
#include "rosidl_runtime_c/primitives_sequence_functions.h"

ROSIDL_GENERATOR_C_IMPORT
bool std_msgs__msg__header__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * std_msgs__msg__header__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool go2_msgs__msg__dev_state__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[33];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("go2_msgs.msg._dev_state.DevState", full_classname_dest, 32) == 0);
  }
  go2_msgs__msg__DevState * ros_message = _ros_message;
  {  // header
    PyObject * field = PyObject_GetAttrString(_pymsg, "header");
    if (!field) {
      return false;
    }
    if (!std_msgs__msg__header__convert_from_py(field, &ros_message->header)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // error_code
    PyObject * field = PyObject_GetAttrString(_pymsg, "error_code");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->error_code = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // state_age_s
    PyObject * field = PyObject_GetAttrString(_pymsg, "state_age_s");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->state_age_s = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // fault
    PyObject * field = PyObject_GetAttrString(_pymsg, "fault");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->fault = (Py_True == field);
    Py_DECREF(field);
  }
  {  // fault_reason
    PyObject * field = PyObject_GetAttrString(_pymsg, "fault_reason");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->fault_reason, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // battery_v
    PyObject * field = PyObject_GetAttrString(_pymsg, "battery_v");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->battery_v = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // max_motor_temp_c
    PyObject * field = PyObject_GetAttrString(_pymsg, "max_motor_temp_c");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->max_motor_temp_c = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // gait_type
    PyObject * field = PyObject_GetAttrString(_pymsg, "gait_type");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->gait_type = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // mode
    PyObject * field = PyObject_GetAttrString(_pymsg, "mode");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->mode = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // body_height_m
    PyObject * field = PyObject_GetAttrString(_pymsg, "body_height_m");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->body_height_m = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // position_m
    PyObject * field = PyObject_GetAttrString(_pymsg, "position_m");
    if (!field) {
      return false;
    }
    {
      // TODO(dirk-thomas) use a better way to check the type before casting
      assert(field->ob_type != NULL);
      assert(field->ob_type->tp_name != NULL);
      assert(strcmp(field->ob_type->tp_name, "numpy.ndarray") == 0);
      PyArrayObject * seq_field = (PyArrayObject *)field;
      Py_INCREF(seq_field);
      assert(PyArray_NDIM(seq_field) == 1);
      assert(PyArray_TYPE(seq_field) == NPY_FLOAT64);
      Py_ssize_t size = 3;
      double * dest = ros_message->position_m;
      for (Py_ssize_t i = 0; i < size; ++i) {
        double tmp = *(npy_float64 *)PyArray_GETPTR1(seq_field, i);
        memcpy(&dest[i], &tmp, sizeof(double));
      }
      Py_DECREF(seq_field);
    }
    Py_DECREF(field);
  }
  {  // velocity_mps
    PyObject * field = PyObject_GetAttrString(_pymsg, "velocity_mps");
    if (!field) {
      return false;
    }
    {
      // TODO(dirk-thomas) use a better way to check the type before casting
      assert(field->ob_type != NULL);
      assert(field->ob_type->tp_name != NULL);
      assert(strcmp(field->ob_type->tp_name, "numpy.ndarray") == 0);
      PyArrayObject * seq_field = (PyArrayObject *)field;
      Py_INCREF(seq_field);
      assert(PyArray_NDIM(seq_field) == 1);
      assert(PyArray_TYPE(seq_field) == NPY_FLOAT64);
      Py_ssize_t size = 3;
      double * dest = ros_message->velocity_mps;
      for (Py_ssize_t i = 0; i < size; ++i) {
        double tmp = *(npy_float64 *)PyArray_GETPTR1(seq_field, i);
        memcpy(&dest[i], &tmp, sizeof(double));
      }
      Py_DECREF(seq_field);
    }
    Py_DECREF(field);
  }
  {  // yaw_speed_radps
    PyObject * field = PyObject_GetAttrString(_pymsg, "yaw_speed_radps");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->yaw_speed_radps = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // roll_rad
    PyObject * field = PyObject_GetAttrString(_pymsg, "roll_rad");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->roll_rad = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // pitch_rad
    PyObject * field = PyObject_GetAttrString(_pymsg, "pitch_rad");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->pitch_rad = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // yaw_rad
    PyObject * field = PyObject_GetAttrString(_pymsg, "yaw_rad");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->yaw_rad = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // foot_force
    PyObject * field = PyObject_GetAttrString(_pymsg, "foot_force");
    if (!field) {
      return false;
    }
    {
      // TODO(dirk-thomas) use a better way to check the type before casting
      assert(field->ob_type != NULL);
      assert(field->ob_type->tp_name != NULL);
      assert(strcmp(field->ob_type->tp_name, "numpy.ndarray") == 0);
      PyArrayObject * seq_field = (PyArrayObject *)field;
      Py_INCREF(seq_field);
      assert(PyArray_NDIM(seq_field) == 1);
      assert(PyArray_TYPE(seq_field) == NPY_FLOAT64);
      Py_ssize_t size = 4;
      double * dest = ros_message->foot_force;
      for (Py_ssize_t i = 0; i < size; ++i) {
        double tmp = *(npy_float64 *)PyArray_GETPTR1(seq_field, i);
        memcpy(&dest[i], &tmp, sizeof(double));
      }
      Py_DECREF(seq_field);
    }
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * go2_msgs__msg__dev_state__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of DevState */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("go2_msgs.msg._dev_state");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "DevState");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  go2_msgs__msg__DevState * ros_message = (go2_msgs__msg__DevState *)raw_ros_message;
  {  // header
    PyObject * field = NULL;
    field = std_msgs__msg__header__convert_to_py(&ros_message->header);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "header", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // error_code
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->error_code);
    {
      int rc = PyObject_SetAttrString(_pymessage, "error_code", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // state_age_s
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->state_age_s);
    {
      int rc = PyObject_SetAttrString(_pymessage, "state_age_s", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // fault
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->fault ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "fault", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // fault_reason
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->fault_reason.data,
      strlen(ros_message->fault_reason.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "fault_reason", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // battery_v
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->battery_v);
    {
      int rc = PyObject_SetAttrString(_pymessage, "battery_v", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // max_motor_temp_c
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->max_motor_temp_c);
    {
      int rc = PyObject_SetAttrString(_pymessage, "max_motor_temp_c", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // gait_type
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->gait_type);
    {
      int rc = PyObject_SetAttrString(_pymessage, "gait_type", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // mode
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->mode);
    {
      int rc = PyObject_SetAttrString(_pymessage, "mode", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // body_height_m
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->body_height_m);
    {
      int rc = PyObject_SetAttrString(_pymessage, "body_height_m", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // position_m
    PyObject * field = NULL;
    field = PyObject_GetAttrString(_pymessage, "position_m");
    if (!field) {
      return NULL;
    }
    assert(field->ob_type != NULL);
    assert(field->ob_type->tp_name != NULL);
    assert(strcmp(field->ob_type->tp_name, "numpy.ndarray") == 0);
    PyArrayObject * seq_field = (PyArrayObject *)field;
    assert(PyArray_NDIM(seq_field) == 1);
    assert(PyArray_TYPE(seq_field) == NPY_FLOAT64);
    assert(sizeof(npy_float64) == sizeof(double));
    npy_float64 * dst = (npy_float64 *)PyArray_GETPTR1(seq_field, 0);
    double * src = &(ros_message->position_m[0]);
    memcpy(dst, src, 3 * sizeof(double));
    Py_DECREF(field);
  }
  {  // velocity_mps
    PyObject * field = NULL;
    field = PyObject_GetAttrString(_pymessage, "velocity_mps");
    if (!field) {
      return NULL;
    }
    assert(field->ob_type != NULL);
    assert(field->ob_type->tp_name != NULL);
    assert(strcmp(field->ob_type->tp_name, "numpy.ndarray") == 0);
    PyArrayObject * seq_field = (PyArrayObject *)field;
    assert(PyArray_NDIM(seq_field) == 1);
    assert(PyArray_TYPE(seq_field) == NPY_FLOAT64);
    assert(sizeof(npy_float64) == sizeof(double));
    npy_float64 * dst = (npy_float64 *)PyArray_GETPTR1(seq_field, 0);
    double * src = &(ros_message->velocity_mps[0]);
    memcpy(dst, src, 3 * sizeof(double));
    Py_DECREF(field);
  }
  {  // yaw_speed_radps
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->yaw_speed_radps);
    {
      int rc = PyObject_SetAttrString(_pymessage, "yaw_speed_radps", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // roll_rad
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->roll_rad);
    {
      int rc = PyObject_SetAttrString(_pymessage, "roll_rad", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // pitch_rad
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->pitch_rad);
    {
      int rc = PyObject_SetAttrString(_pymessage, "pitch_rad", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // yaw_rad
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->yaw_rad);
    {
      int rc = PyObject_SetAttrString(_pymessage, "yaw_rad", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // foot_force
    PyObject * field = NULL;
    field = PyObject_GetAttrString(_pymessage, "foot_force");
    if (!field) {
      return NULL;
    }
    assert(field->ob_type != NULL);
    assert(field->ob_type->tp_name != NULL);
    assert(strcmp(field->ob_type->tp_name, "numpy.ndarray") == 0);
    PyArrayObject * seq_field = (PyArrayObject *)field;
    assert(PyArray_NDIM(seq_field) == 1);
    assert(PyArray_TYPE(seq_field) == NPY_FLOAT64);
    assert(sizeof(npy_float64) == sizeof(double));
    npy_float64 * dst = (npy_float64 *)PyArray_GETPTR1(seq_field, 0);
    double * src = &(ros_message->foot_force[0]);
    memcpy(dst, src, 4 * sizeof(double));
    Py_DECREF(field);
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
