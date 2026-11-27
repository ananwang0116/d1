#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__Event() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__msg__Event__init(msg: *mut Event) -> bool;
    fn go2_msgs__msg__Event__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Event>, size: usize) -> bool;
    fn go2_msgs__msg__Event__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Event>);
    fn go2_msgs__msg__Event__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Event>, out_seq: *mut rosidl_runtime_rs::Sequence<Event>) -> bool;
}

// Corresponds to go2_msgs__msg__Event
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// One decision or state change (spec P7 / section 8). Published on /<layer>_event and appended to <run>/events.log.
/// Text form: " <name> key=value key=value"

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Event {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// dev | loc | per | mot | safe | task | run
    pub layer: rosidl_runtime_rs::String,

    /// upper-case event name, e.g. LIMIT, SKIP, START
    pub name: rosidl_runtime_rs::String,

    /// key = value pairs, keys carry units (gap_m, used_s)
    pub fields: rosidl_runtime_rs::Sequence<diagnostic_msgs::msg::rmw::KeyValue>,

}



impl Default for Event {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__msg__Event__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__msg__Event__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Event {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__Event__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__Event__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__Event__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Event {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Event where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/msg/Event";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__Event() }
  }
}


#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__DevState() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__msg__DevState__init(msg: *mut DevState) -> bool;
    fn go2_msgs__msg__DevState__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<DevState>, size: usize) -> bool;
    fn go2_msgs__msg__DevState__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<DevState>);
    fn go2_msgs__msg__DevState__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<DevState>, out_seq: *mut rosidl_runtime_rs::Sequence<DevState>) -> bool;
}

// Corresponds to go2_msgs__msg__DevState
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// /dev_state: the dog's state from dev_bridge (replaces /bridge_status + /bridge_sport_state, which were
/// index-addressed Float64MultiArray arrays and were misread once). Named fields only.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct DevState {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// health
    /// SportModeState.error_code; 100 is this dog's normal idle value (whitelisted)
    pub error_code: i32,

    /// age of the newest rt/sportmodestate sample
    pub state_age_s: f64,

    /// true = the dog must not be driven
    pub fault: bool,

    /// empty when fault == false
    pub fault_reason: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub battery_v: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub max_motor_temp_c: f64,

    /// the dog's own estimate (independent reference for Leg-KILO; never used for localisation)
    pub gait_type: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub mode: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub body_height_m: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub position_m: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub velocity_mps: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub yaw_speed_radps: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub roll_rad: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub pitch_rad: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub yaw_rad: f64,

    /// raw units; always 0 on this dog so far
    pub foot_force: [f64; 4],

}



impl Default for DevState {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__msg__DevState__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__msg__DevState__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for DevState {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__DevState__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__DevState__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__DevState__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for DevState {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for DevState where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/msg/DevState";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__DevState() }
  }
}


#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__LocStatus() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__msg__LocStatus__init(msg: *mut LocStatus) -> bool;
    fn go2_msgs__msg__LocStatus__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<LocStatus>, size: usize) -> bool;
    fn go2_msgs__msg__LocStatus__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<LocStatus>);
    fn go2_msgs__msg__LocStatus__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<LocStatus>, out_seq: *mut rosidl_runtime_rs::Sequence<LocStatus>) -> bool;
}

// Corresponds to go2_msgs__msg__LocStatus
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// /loc_status from loc_pose: the single judge of "is the localisation trustworthy" (spec 4).

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub state: u8,

    /// why not OK; empty when OK
    pub reason: rosidl_runtime_rs::String,

    /// age of the newest /kilo_odom
    pub kilo_age_s: f64,

    /// last /loc_map_score, NaN when unknown
    pub map_score: f64,

}

impl LocStatus {

    // This constant is not documented.
    #[allow(missing_docs)]
    pub const OK: u8 = 0;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const DEGRADED: u8 = 1;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const LOST: u8 = 2;

}


impl Default for LocStatus {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__msg__LocStatus__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__msg__LocStatus__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for LocStatus {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__LocStatus__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__LocStatus__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__LocStatus__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for LocStatus {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for LocStatus where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/msg/LocStatus";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__LocStatus() }
  }
}


#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__SafeStatus() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__msg__SafeStatus__init(msg: *mut SafeStatus) -> bool;
    fn go2_msgs__msg__SafeStatus__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<SafeStatus>, size: usize) -> bool;
    fn go2_msgs__msg__SafeStatus__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<SafeStatus>);
    fn go2_msgs__msg__SafeStatus__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<SafeStatus>, out_seq: *mut rosidl_runtime_rs::Sequence<SafeStatus>) -> bool;
}

// Corresponds to go2_msgs__msg__SafeStatus
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// /safe_status from safe_gate: what was limited and why (spec 2, L4). safe_gate only limits, never creates motion.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct SafeStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// true while any component of the command is reduced
    pub limiting: bool,

    /// front | back | left | right | turn | all | ""
    pub direction: rosidl_runtime_rs::String,

    /// obstacle | stale_scan | loc_lost | dev_fault | no_input | ""
    pub reason: rosidl_runtime_rs::String,

    /// free distance in the limited direction, NaN when unknown
    pub gap_m: f64,

    /// distance needed to stop from the incoming speed
    pub brake_distance_m: f64,

    /// vx_mps vy_mps wz_radps from /mot_cmd_vel
    pub cmd_in: [f64; 3],

    /// vx_mps vy_mps wz_radps on /safe_cmd_vel
    pub cmd_out: [f64; 3],

}



impl Default for SafeStatus {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__msg__SafeStatus__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__msg__SafeStatus__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for SafeStatus {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__SafeStatus__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__SafeStatus__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__SafeStatus__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for SafeStatus {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for SafeStatus where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/msg/SafeStatus";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__SafeStatus() }
  }
}


#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__TaskCmd() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__msg__TaskCmd__init(msg: *mut TaskCmd) -> bool;
    fn go2_msgs__msg__TaskCmd__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<TaskCmd>, size: usize) -> bool;
    fn go2_msgs__msg__TaskCmd__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<TaskCmd>);
    fn go2_msgs__msg__TaskCmd__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<TaskCmd>, out_seq: *mut rosidl_runtime_rs::Sequence<TaskCmd>) -> bool;
}

// Corresponds to go2_msgs__msg__TaskCmd
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// /task_cmd from task_cli to task_executor. task_cli only sends; every judgement is in task_executor (spec 6.5).

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct TaskCmd {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub command: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub arg: rosidl_runtime_rs::String,

}

impl TaskCmd {
    /// start collecting waypoints from /goal_pose
    pub const COLLECT: &'static str = "collect";


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const RUN_ONCE: &'static str = "run_once";


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const RUN_LOOP: &'static str = "run_loop";

    /// drop the last collected waypoint
    pub const UNDO: &'static str = "undo";


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const CLEAR: &'static str = "clear";

    /// stop the current task (the dog stops; the remote is the e-stop)
    pub const CANCEL: &'static str = "cancel";

    /// arg = mission name
    pub const SAVE: &'static str = "save";

    /// arg = mission name
    pub const LOAD: &'static str = "load";

}


impl Default for TaskCmd {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__msg__TaskCmd__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__msg__TaskCmd__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for TaskCmd {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__TaskCmd__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__TaskCmd__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__TaskCmd__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for TaskCmd {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for TaskCmd where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/msg/TaskCmd";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__TaskCmd() }
  }
}


#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__TaskStatus() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__msg__TaskStatus__init(msg: *mut TaskStatus) -> bool;
    fn go2_msgs__msg__TaskStatus__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<TaskStatus>, size: usize) -> bool;
    fn go2_msgs__msg__TaskStatus__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<TaskStatus>);
    fn go2_msgs__msg__TaskStatus__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<TaskStatus>, out_seq: *mut rosidl_runtime_rs::Sequence<TaskStatus>) -> bool;
}

// Corresponds to go2_msgs__msg__TaskStatus
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// /task_status from task_executor.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct TaskStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// mission name, "" for a single goal
    pub mission: rosidl_runtime_rs::String,

    /// idle | collecting | once | loop
    pub mode: rosidl_runtime_rs::String,

    /// -1 when idle
    pub waypoint_index: i32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub waypoint_count: i32,

    /// PENDING | APPROACH | RECOVER | ARRIVED | SKIPPED
    pub waypoint_state: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub budget_used_s: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub tries: i32,

    /// along the path, NaN when unknown
    pub remaining_m: f64,

}



impl Default for TaskStatus {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__msg__TaskStatus__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__msg__TaskStatus__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for TaskStatus {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__TaskStatus__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__TaskStatus__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__TaskStatus__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for TaskStatus {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for TaskStatus where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/msg/TaskStatus";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__TaskStatus() }
  }
}


#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__RecoverCmd() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__msg__RecoverCmd__init(msg: *mut RecoverCmd) -> bool;
    fn go2_msgs__msg__RecoverCmd__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<RecoverCmd>, size: usize) -> bool;
    fn go2_msgs__msg__RecoverCmd__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<RecoverCmd>);
    fn go2_msgs__msg__RecoverCmd__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<RecoverCmd>, out_seq: *mut rosidl_runtime_rs::Sequence<RecoverCmd>) -> bool;
}

// Corresponds to go2_msgs__msg__RecoverCmd
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// /mot_recover_cmd from task_executor to mot_recover (spec 6.3 recovery ladder). Result: event RECOVER_DONE id=.. result=..

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct RecoverCmd {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// chosen by the requester, echoed in the result event
    pub id: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub action: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub value: f64,

}

impl RecoverCmd {
    /// value = distance to back up (positive)
    pub const BACKUP: &'static str = "backup";

    /// value = relative turn (+ = left)
    pub const TURN: &'static str = "turn";

    /// value = absolute yaw in frame odom
    pub const TURN_TO: &'static str = "turn_to";

    /// abort the running motion
    pub const STOP: &'static str = "stop";

}


impl Default for RecoverCmd {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__msg__RecoverCmd__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__msg__RecoverCmd__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for RecoverCmd {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__RecoverCmd__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__RecoverCmd__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__RecoverCmd__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for RecoverCmd {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for RecoverCmd where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/msg/RecoverCmd";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__RecoverCmd() }
  }
}


#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__NavGoal() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__msg__NavGoal__init(msg: *mut NavGoal) -> bool;
    fn go2_msgs__msg__NavGoal__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<NavGoal>, size: usize) -> bool;
    fn go2_msgs__msg__NavGoal__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<NavGoal>);
    fn go2_msgs__msg__NavGoal__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<NavGoal>, out_seq: *mut rosidl_runtime_rs::Sequence<NavGoal>) -> bool;
}

// Corresponds to go2_msgs__msg__NavGoal
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// /mot_nav_goal from task_executor to mot_nav (replaces the Nav2 ComputePathToPose / FollowPath actions).
/// One goal at a time. Re-send it about once a second as a keep-alive: mot_nav treats a goal that was not refreshed for
/// goal_timeout_s as cancelled (the executor died -> the dog stops). A new `id` forces a fresh plan; active=false cancels.
///
/// Two kinds of goal:
///   point goal  (follow_path=false): plan with A* from the dog to (x, y).
///   path goal   (follow_path=true):  follow the taught polyline path_x/path_y (map frame) as it is: no A* on it. A far-off dog
///               first joins it (A* to the nearest path point); a blocked stretch is detoured (A* to a later path point).
///               (x, y) is the path's last point.
/// After arriving (body centre within radius_m), use_yaw=true makes mot_nav turn on the spot to `yaw` and only then report ARRIVED.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct NavGoal {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub id: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub active: bool,

    /// frame map
    pub x: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub y: f64,

    /// arrived = body centre within this radius
    pub radius_m: f64,

    /// 100 = speeds.yaml limits; the executor lowers it while localisation is DEGRADED
    pub speed_pct: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub use_yaw: bool,

    /// frame map, only when use_yaw
    pub yaw: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub follow_path: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub path_x: rosidl_runtime_rs::Sequence<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub path_y: rosidl_runtime_rs::Sequence<f64>,

}



impl Default for NavGoal {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__msg__NavGoal__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__msg__NavGoal__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for NavGoal {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__NavGoal__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__NavGoal__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__NavGoal__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for NavGoal {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for NavGoal where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/msg/NavGoal";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__NavGoal() }
  }
}


#[link(name = "go2_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__NavStatus() -> *const std::ffi::c_void;
}

#[link(name = "go2_msgs__rosidl_generator_c")]
extern "C" {
    fn go2_msgs__msg__NavStatus__init(msg: *mut NavStatus) -> bool;
    fn go2_msgs__msg__NavStatus__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<NavStatus>, size: usize) -> bool;
    fn go2_msgs__msg__NavStatus__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<NavStatus>);
    fn go2_msgs__msg__NavStatus__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<NavStatus>, out_seq: *mut rosidl_runtime_rs::Sequence<NavStatus>) -> bool;
}

// Corresponds to go2_msgs__msg__NavStatus
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// /mot_nav_status from mot_nav (10 Hz): what it is doing for the goal `id`.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct NavStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub id: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub state: u8,

    /// FAILED / waiting: no_map | no_pose | no_path | blocked | goal_blocked | start_blocked | ""
    pub reason: rosidl_runtime_rs::String,

    /// along the path, NaN when there is no path
    pub remaining_m: f64,

    /// distance from the body centre to the nearest wall / obstacle, NaN unknown
    pub clearance_m: f64,

    /// age of the path being followed, NaN when none
    pub plan_age_s: f64,

}

impl NavStatus {

    // This constant is not documented.
    #[allow(missing_docs)]
    pub const IDLE: u8 = 0;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const FOLLOWING: u8 = 1;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const ARRIVED: u8 = 2;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const FAILED: u8 = 3;

}


impl Default for NavStatus {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !go2_msgs__msg__NavStatus__init(&mut msg as *mut _) {
        panic!("Call to go2_msgs__msg__NavStatus__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for NavStatus {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__NavStatus__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__NavStatus__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { go2_msgs__msg__NavStatus__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for NavStatus {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for NavStatus where Self: Sized {
  const TYPE_NAME: &'static str = "go2_msgs/msg/NavStatus";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__go2_msgs__msg__NavStatus() }
  }
}


