#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__srv__NavCheck_Request() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__srv__NavCheck_Request__init(msg: *mut NavCheck_Request) -> bool;
    fn go2_msgs__srv__NavCheck_Request__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<NavCheck_Request>, size: usize) -> bool;
    fn go2_msgs__srv__NavCheck_Request__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<NavCheck_Request>);
    fn go2_msgs__srv__NavCheck_Request__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<NavCheck_Request>, out_seq: *mut rosidl_runtime_rs::Sequence<NavCheck_Request>) -> bool;
}

// Corresponds to go2_msgs__srv__NavCheck_Request
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct NavCheck_Request {

    // This member is not documented.
    #[allow(missing_docs)]
    pub x: rosidl_runtime_rs::Sequence<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub y: rosidl_runtime_rs::Sequence<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub radius_m: rosidl_runtime_rs::Sequence<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub path_off: rosidl_runtime_rs::Sequence<u32>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub path_x: rosidl_runtime_rs::Sequence<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub path_y: rosidl_runtime_rs::Sequence<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub use_start: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub start_x: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub start_y: f64,

}



impl Default for NavCheck_Request {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__srv__NavCheck_Request__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__srv__NavCheck_Request__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for NavCheck_Request {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__srv__NavCheck_Request__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__srv__NavCheck_Request__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__srv__NavCheck_Request__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for NavCheck_Request {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for NavCheck_Request where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/srv/NavCheck_Request";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__srv__NavCheck_Request() }
  }
}


#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__srv__NavCheck_Response() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__srv__NavCheck_Response__init(msg: *mut NavCheck_Response) -> bool;
    fn go2_msgs__srv__NavCheck_Response__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<NavCheck_Response>, size: usize) -> bool;
    fn go2_msgs__srv__NavCheck_Response__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<NavCheck_Response>);
    fn go2_msgs__srv__NavCheck_Response__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<NavCheck_Response>, out_seq: *mut rosidl_runtime_rs::Sequence<NavCheck_Response>) -> bool;
}

// Corresponds to go2_msgs__srv__NavCheck_Response
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct NavCheck_Response {
    /// false when no costmap has arrived yet (reason[] is then empty)
    pub available: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub ok: rosidl_runtime_rs::Sequence<bool>,

    /// "" when ok, else a short problem text
    pub reason: rosidl_runtime_rs::Sequence<rosidl_runtime_rs::String>,

    /// length of the A* leg to this waypoint (0 for the first one without use_start)
    pub leg_m: rosidl_runtime_rs::Sequence<f64>,

    /// Geometry of those A* legs, for display only (the web console draws the later legs of a route): leg k is
    /// leg_path_x/y[leg_path_off[k] : leg_path_off[k+1]] (leg_path_off has n+1 entries; an empty range = no leg for that waypoint).
    pub leg_path_off: rosidl_runtime_rs::Sequence<u32>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub leg_path_x: rosidl_runtime_rs::Sequence<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub leg_path_y: rosidl_runtime_rs::Sequence<f64>,

}



impl Default for NavCheck_Response {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__srv__NavCheck_Response__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__srv__NavCheck_Response__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for NavCheck_Response {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__srv__NavCheck_Response__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__srv__NavCheck_Response__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__srv__NavCheck_Response__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for NavCheck_Response {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for NavCheck_Response where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/srv/NavCheck_Response";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__srv__NavCheck_Response() }
  }
}






#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_service_type_support_handle__go2_msgs__srv__NavCheck() -> *const std::ffi::c_void;
}

// Corresponds to go2_msgs__srv__NavCheck
#[allow(missing_docs, non_camel_case_types)]
pub struct NavCheck;

impl rosidl_runtime_rs::Service for NavCheck {
    type Request = NavCheck_Request;
    type Response = NavCheck_Response;

    fn get_type_support() -> *const std::ffi::c_void {
        // SAFETY: No preconditions for this function.
        unsafe { rosidl_typesupport_c__get_service_type_support_handle__go2_msgs__srv__NavCheck() }
    }
}


