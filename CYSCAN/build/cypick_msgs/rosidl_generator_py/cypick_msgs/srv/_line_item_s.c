// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from cypick_msgs:srv/LineItem.idl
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
#include "cypick_msgs/srv/detail/line_item__struct.h"
#include "cypick_msgs/srv/detail/line_item__functions.h"

#include "rosidl_runtime_c/string.h"
#include "rosidl_runtime_c/string_functions.h"


ROSIDL_GENERATOR_C_EXPORT
bool cypick_msgs__srv__line_item__request__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[44];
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
    assert(strncmp("cypick_msgs.srv._line_item.LineItem_Request", full_classname_dest, 43) == 0);
  }
  cypick_msgs__srv__LineItem_Request * ros_message = _ros_message;
  {  // sku
    PyObject * field = PyObject_GetAttrString(_pymsg, "sku");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->sku, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // quantity
    PyObject * field = PyObject_GetAttrString(_pymsg, "quantity");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->quantity = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // pick_current
    PyObject * field = PyObject_GetAttrString(_pymsg, "pick_current");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->pick_current = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // pick_total
    PyObject * field = PyObject_GetAttrString(_pymsg, "pick_total");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->pick_total = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // expected_width
    PyObject * field = PyObject_GetAttrString(_pymsg, "expected_width");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->expected_width = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // expected_length
    PyObject * field = PyObject_GetAttrString(_pymsg, "expected_length");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->expected_length = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // units
    PyObject * field = PyObject_GetAttrString(_pymsg, "units");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->units, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // tolerance_pct
    PyObject * field = PyObject_GetAttrString(_pymsg, "tolerance_pct");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->tolerance_pct = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // zpl_data_base64
    PyObject * field = PyObject_GetAttrString(_pymsg, "zpl_data_base64");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->zpl_data_base64, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // autobagger_mode
    PyObject * field = PyObject_GetAttrString(_pymsg, "autobagger_mode");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->autobagger_mode = (Py_True == field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * cypick_msgs__srv__line_item__request__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of LineItem_Request */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("cypick_msgs.srv._line_item");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "LineItem_Request");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  cypick_msgs__srv__LineItem_Request * ros_message = (cypick_msgs__srv__LineItem_Request *)raw_ros_message;
  {  // sku
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->sku.data,
      strlen(ros_message->sku.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "sku", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // quantity
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->quantity);
    {
      int rc = PyObject_SetAttrString(_pymessage, "quantity", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // pick_current
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->pick_current);
    {
      int rc = PyObject_SetAttrString(_pymessage, "pick_current", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // pick_total
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->pick_total);
    {
      int rc = PyObject_SetAttrString(_pymessage, "pick_total", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // expected_width
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->expected_width);
    {
      int rc = PyObject_SetAttrString(_pymessage, "expected_width", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // expected_length
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->expected_length);
    {
      int rc = PyObject_SetAttrString(_pymessage, "expected_length", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // units
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->units.data,
      strlen(ros_message->units.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "units", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // tolerance_pct
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->tolerance_pct);
    {
      int rc = PyObject_SetAttrString(_pymessage, "tolerance_pct", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // zpl_data_base64
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->zpl_data_base64.data,
      strlen(ros_message->zpl_data_base64.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "zpl_data_base64", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // autobagger_mode
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->autobagger_mode ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "autobagger_mode", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}

#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
// already included above
// #include <Python.h>
// already included above
// #include <stdbool.h>
// already included above
// #include "numpy/ndarrayobject.h"
// already included above
// #include "rosidl_runtime_c/visibility_control.h"
// already included above
// #include "cypick_msgs/srv/detail/line_item__struct.h"
// already included above
// #include "cypick_msgs/srv/detail/line_item__functions.h"

// already included above
// #include "rosidl_runtime_c/string.h"
// already included above
// #include "rosidl_runtime_c/string_functions.h"


ROSIDL_GENERATOR_C_EXPORT
bool cypick_msgs__srv__line_item__response__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[45];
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
    assert(strncmp("cypick_msgs.srv._line_item.LineItem_Response", full_classname_dest, 44) == 0);
  }
  cypick_msgs__srv__LineItem_Response * ros_message = _ros_message;
  {  // success
    PyObject * field = PyObject_GetAttrString(_pymsg, "success");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->success = (Py_True == field);
    Py_DECREF(field);
  }
  {  // message
    PyObject * field = PyObject_GetAttrString(_pymsg, "message");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->message, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * cypick_msgs__srv__line_item__response__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of LineItem_Response */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("cypick_msgs.srv._line_item");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "LineItem_Response");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  cypick_msgs__srv__LineItem_Response * ros_message = (cypick_msgs__srv__LineItem_Response *)raw_ros_message;
  {  // success
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->success ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "success", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // message
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->message.data,
      strlen(ros_message->message.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "message", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
