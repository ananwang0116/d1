#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};




// Corresponds to go2_msgs__srv__NavCheck_Request

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct NavCheck_Request {

    // This member is not documented.
    #[allow(missing_docs)]
    pub x: Vec<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub y: Vec<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub radius_m: Vec<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub path_off: Vec<u32>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub path_x: Vec<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub path_y: Vec<f64>,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::NavCheck_Request::default())
  }
}

impl rosidl_runtime_rs::Message for NavCheck_Request {
  type RmwMsg = super::srv::rmw::NavCheck_Request;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        x: msg.x.as_slice().into(),
        y: msg.y.as_slice().into(),
        radius_m: msg.radius_m.as_slice().into(),
        path_off: msg.path_off.as_slice().into(),
        path_x: msg.path_x.as_slice().into(),
        path_y: msg.path_y.as_slice().into(),
        use_start: msg.use_start,
        start_x: msg.start_x,
        start_y: msg.start_y,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        x: msg.x.as_slice().into(),
        y: msg.y.as_slice().into(),
        radius_m: msg.radius_m.as_slice().into(),
        path_off: msg.path_off.as_slice().into(),
        path_x: msg.path_x.as_slice().into(),
        path_y: msg.path_y.as_slice().into(),
      use_start: msg.use_start,
      start_x: msg.start_x,
      start_y: msg.start_y,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      x: msg.x.into(),
      y: msg.y.into(),
      radius_m: msg.radius_m.into(),
      path_off: msg.path_off.into(),
      path_x: msg.path_x.into(),
      path_y: msg.path_y.into(),
      use_start: msg.use_start,
      start_x: msg.start_x,
      start_y: msg.start_y,
    }
  }
}


// Corresponds to go2_msgs__srv__NavCheck_Response

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct NavCheck_Response {
    /// false when no costmap has arrived yet (reason[] is then empty)
    pub available: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub ok: Vec<bool>,

    /// "" when ok, else a short problem text
    pub reason: Vec<std::string::String>,

    /// length of the A* leg to this waypoint (0 for the first one without use_start)
    pub leg_m: Vec<f64>,

    /// Geometry of those A* legs, for display only (the web console draws the later legs of a route): leg k is
    /// leg_path_x/y[leg_path_off[k] : leg_path_off[k+1]] (leg_path_off has n+1 entries; an empty range = no leg for that waypoint).
    pub leg_path_off: Vec<u32>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub leg_path_x: Vec<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub leg_path_y: Vec<f64>,

}



impl Default for NavCheck_Response {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::NavCheck_Response::default())
  }
}

impl rosidl_runtime_rs::Message for NavCheck_Response {
  type RmwMsg = super::srv::rmw::NavCheck_Response;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        available: msg.available,
        ok: msg.ok.as_slice().into(),
        reason: msg.reason
          .into_iter()
          .map(|elem| elem.as_str().into())
          .collect(),
        leg_m: msg.leg_m.as_slice().into(),
        leg_path_off: msg.leg_path_off.as_slice().into(),
        leg_path_x: msg.leg_path_x.as_slice().into(),
        leg_path_y: msg.leg_path_y.as_slice().into(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      available: msg.available,
        ok: msg.ok.as_slice().into(),
        reason: msg.reason
          .iter()
          .map(|elem| elem.as_str().into())
          .collect(),
        leg_m: msg.leg_m.as_slice().into(),
        leg_path_off: msg.leg_path_off.as_slice().into(),
        leg_path_x: msg.leg_path_x.as_slice().into(),
        leg_path_y: msg.leg_path_y.as_slice().into(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      available: msg.available,
      ok: msg.ok.into(),
      reason: msg.reason
          .into_iter()
          .map(|elem| elem.to_string())
          .collect(),
      leg_m: msg.leg_m.into(),
      leg_path_off: msg.leg_path_off.into(),
      leg_path_x: msg.leg_path_x.into(),
      leg_path_y: msg.leg_path_y.into(),
    }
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


