// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from cypick_msgs:msg/Detection.idl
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
#include "cypick_msgs/msg/detail/detection__struct.h"
#include "cypick_msgs/msg/detail/detection__functions.h"

#include "rosidl_runtime_c/string.h"
#include "rosidl_runtime_c/string_functions.h"

ROSIDL_GENERATOR_C_IMPORT
bool geometry_msgs__msg__pose__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * geometry_msgs__msg__pose__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool cypick_msgs__msg__detection__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[37];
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
    assert(strncmp("cypick_msgs.msg._detection.Detection", full_classname_dest, 36) == 0);
  }
  cypick_msgs__msg__Detection * ros_message = _ros_message;
  {  // class_id
    PyObject * field = PyObject_GetAttrString(_pymsg, "class_id");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->class_id, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // confidence
    PyObject * field = PyObject_GetAttrString(_pymsg, "confidence");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->confidence = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // rect_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "rect_x");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->rect_x = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // rect_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "rect_y");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->rect_y = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // rect_width
    PyObject * field = PyObject_GetAttrString(_pymsg, "rect_width");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->rect_width = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // rect_height
    PyObject * field = PyObject_GetAttrString(_pymsg, "rect_height");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->rect_height = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // center_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "center_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->center_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // center_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "center_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->center_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // depth
    PyObject * field = PyObject_GetAttrString(_pymsg, "depth");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->depth = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // flatness_score
    PyObject * field = PyObject_GetAttrString(_pymsg, "flatness_score");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->flatness_score = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // normal_score
    PyObject * field = PyObject_GetAttrString(_pymsg, "normal_score");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->normal_score = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // base_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "base_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->base_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // base_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "base_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->base_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // base_z
    PyObject * field = PyObject_GetAttrString(_pymsg, "base_z");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->base_z = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // physical_width
    PyObject * field = PyObject_GetAttrString(_pymsg, "physical_width");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->physical_width = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // physical_height
    PyObject * field = PyObject_GetAttrString(_pymsg, "physical_height");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->physical_height = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // pose
    PyObject * field = PyObject_GetAttrString(_pymsg, "pose");
    if (!field) {
      return false;
    }
    if (!geometry_msgs__msg__pose__convert_from_py(field, &ros_message->pose)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * cypick_msgs__msg__detection__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of Detection */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("cypick_msgs.msg._detection");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "Detection");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  cypick_msgs__msg__Detection * ros_message = (cypick_msgs__msg__Detection *)raw_ros_message;
  {  // class_id
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->class_id.data,
      strlen(ros_message->class_id.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "class_id", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // confidence
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->confidence);
    {
      int rc = PyObject_SetAttrString(_pymessage, "confidence", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rect_x
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->rect_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rect_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rect_y
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->rect_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rect_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rect_width
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->rect_width);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rect_width", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rect_height
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->rect_height);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rect_height", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // center_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->center_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "center_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // center_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->center_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "center_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // depth
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->depth);
    {
      int rc = PyObject_SetAttrString(_pymessage, "depth", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // flatness_score
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->flatness_score);
    {
      int rc = PyObject_SetAttrString(_pymessage, "flatness_score", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // normal_score
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->normal_score);
    {
      int rc = PyObject_SetAttrString(_pymessage, "normal_score", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // base_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->base_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "base_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // base_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->base_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "base_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // base_z
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->base_z);
    {
      int rc = PyObject_SetAttrString(_pymessage, "base_z", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // physical_width
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->physical_width);
    {
      int rc = PyObject_SetAttrString(_pymessage, "physical_width", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // physical_height
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->physical_height);
    {
      int rc = PyObject_SetAttrString(_pymessage, "physical_height", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // pose
    PyObject * field = NULL;
    field = geometry_msgs__msg__pose__convert_to_py(&ros_message->pose);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "pose", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
