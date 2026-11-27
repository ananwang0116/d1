#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to go2_msgs__msg__Event
/// One decision or state change (spec P7 / section 8). Published on /<layer>_event and appended to <run>/events.log.
/// Text form: " <name> key=value key=value"

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Event {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

    /// dev | loc | per | mot | safe | task | run
    pub layer: std::string::String,

    /// upper-case event name, e.g. LIMIT, SKIP, START
    pub name: std::string::String,

    /// key = value pairs, keys carry units (gap_m, used_s)
    pub fields: Vec<diagnostic_msgs::msg::KeyValue>,

}



impl Default for Event {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::Event::default())
  }
}

impl rosidl_runtime_rs::Message for Event {
  type RmwMsg = super::msg::rmw::Event;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        layer: msg.layer.as_str().into(),
        name: msg.name.as_str().into(),
        fields: msg.fields
          .into_iter()
          .map(|elem| diagnostic_msgs::msg::KeyValue::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        layer: msg.layer.as_str().into(),
        name: msg.name.as_str().into(),
        fields: msg.fields
          .iter()
          .map(|elem| diagnostic_msgs::msg::KeyValue::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      layer: msg.layer.to_string(),
      name: msg.name.to_string(),
      fields: msg.fields
          .into_iter()
          .map(diagnostic_msgs::msg::KeyValue::from_rmw_message)
          .collect(),
    }
  }
}


// Corresponds to go2_msgs__msg__DevState
/// /dev_state: the dog's state from dev_bridge (replaces /bridge_status + /bridge_sport_state, which were
/// index-addressed Float64MultiArray arrays and were misread once). Named fields only.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct DevState {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

    /// health
    /// SportModeState.error_code; 100 is this dog's normal idle value (whitelisted)
    pub error_code: i32,

    /// age of the newest rt/sportmodestate sample
    pub state_age_s: f64,

    /// true = the dog must not be driven
    pub fault: bool,

    /// empty when fault == false
    pub fault_reason: std::string::String,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::DevState::default())
  }
}

impl rosidl_runtime_rs::Message for DevState {
  type RmwMsg = super::msg::rmw::DevState;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        error_code: msg.error_code,
        state_age_s: msg.state_age_s,
        fault: msg.fault,
        fault_reason: msg.fault_reason.as_str().into(),
        battery_v: msg.battery_v,
        max_motor_temp_c: msg.max_motor_temp_c,
        gait_type: msg.gait_type,
        mode: msg.mode,
        body_height_m: msg.body_height_m,
        position_m: msg.position_m,
        velocity_mps: msg.velocity_mps,
        yaw_speed_radps: msg.yaw_speed_radps,
        roll_rad: msg.roll_rad,
        pitch_rad: msg.pitch_rad,
        yaw_rad: msg.yaw_rad,
        foot_force: msg.foot_force,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      error_code: msg.error_code,
      state_age_s: msg.state_age_s,
      fault: msg.fault,
        fault_reason: msg.fault_reason.as_str().into(),
      battery_v: msg.battery_v,
      max_motor_temp_c: msg.max_motor_temp_c,
      gait_type: msg.gait_type,
      mode: msg.mode,
      body_height_m: msg.body_height_m,
        position_m: msg.position_m,
        velocity_mps: msg.velocity_mps,
      yaw_speed_radps: msg.yaw_speed_radps,
      roll_rad: msg.roll_rad,
      pitch_rad: msg.pitch_rad,
      yaw_rad: msg.yaw_rad,
        foot_force: msg.foot_force,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      error_code: msg.error_code,
      state_age_s: msg.state_age_s,
      fault: msg.fault,
      fault_reason: msg.fault_reason.to_string(),
      battery_v: msg.battery_v,
      max_motor_temp_c: msg.max_motor_temp_c,
      gait_type: msg.gait_type,
      mode: msg.mode,
      body_height_m: msg.body_height_m,
      position_m: msg.position_m,
      velocity_mps: msg.velocity_mps,
      yaw_speed_radps: msg.yaw_speed_radps,
      roll_rad: msg.roll_rad,
      pitch_rad: msg.pitch_rad,
      yaw_rad: msg.yaw_rad,
      foot_force: msg.foot_force,
    }
  }
}


// Corresponds to go2_msgs__msg__LocStatus
/// /loc_status from loc_pose: the single judge of "is the localisation trustworthy" (spec 4).

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub state: u8,

    /// why not OK; empty when OK
    pub reason: std::string::String,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::LocStatus::default())
  }
}

impl rosidl_runtime_rs::Message for LocStatus {
  type RmwMsg = super::msg::rmw::LocStatus;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        state: msg.state,
        reason: msg.reason.as_str().into(),
        kilo_age_s: msg.kilo_age_s,
        map_score: msg.map_score,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      state: msg.state,
        reason: msg.reason.as_str().into(),
      kilo_age_s: msg.kilo_age_s,
      map_score: msg.map_score,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      state: msg.state,
      reason: msg.reason.to_string(),
      kilo_age_s: msg.kilo_age_s,
      map_score: msg.map_score,
    }
  }
}


// Corresponds to go2_msgs__msg__SafeStatus
/// /safe_status from safe_gate: what was limited and why (spec 2, L4). safe_gate only limits, never creates motion.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct SafeStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

    /// true while any component of the command is reduced
    pub limiting: bool,

    /// front | back | left | right | turn | all | ""
    pub direction: std::string::String,

    /// obstacle | stale_scan | loc_lost | dev_fault | no_input | ""
    pub reason: std::string::String,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::SafeStatus::default())
  }
}

impl rosidl_runtime_rs::Message for SafeStatus {
  type RmwMsg = super::msg::rmw::SafeStatus;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        limiting: msg.limiting,
        direction: msg.direction.as_str().into(),
        reason: msg.reason.as_str().into(),
        gap_m: msg.gap_m,
        brake_distance_m: msg.brake_distance_m,
        cmd_in: msg.cmd_in,
        cmd_out: msg.cmd_out,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      limiting: msg.limiting,
        direction: msg.direction.as_str().into(),
        reason: msg.reason.as_str().into(),
      gap_m: msg.gap_m,
      brake_distance_m: msg.brake_distance_m,
        cmd_in: msg.cmd_in,
        cmd_out: msg.cmd_out,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      limiting: msg.limiting,
      direction: msg.direction.to_string(),
      reason: msg.reason.to_string(),
      gap_m: msg.gap_m,
      brake_distance_m: msg.brake_distance_m,
      cmd_in: msg.cmd_in,
      cmd_out: msg.cmd_out,
    }
  }
}


// Corresponds to go2_msgs__msg__TaskCmd
/// /task_cmd from task_cli to task_executor. task_cli only sends; every judgement is in task_executor (spec 6.5).

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct TaskCmd {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub command: std::string::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub arg: std::string::String,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::TaskCmd::default())
  }
}

impl rosidl_runtime_rs::Message for TaskCmd {
  type RmwMsg = super::msg::rmw::TaskCmd;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        command: msg.command.as_str().into(),
        arg: msg.arg.as_str().into(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        command: msg.command.as_str().into(),
        arg: msg.arg.as_str().into(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      command: msg.command.to_string(),
      arg: msg.arg.to_string(),
    }
  }
}


// Corresponds to go2_msgs__msg__TaskStatus
/// /task_status from task_executor.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct TaskStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

    /// mission name, "" for a single goal
    pub mission: std::string::String,

    /// idle | collecting | once | loop
    pub mode: std::string::String,

    /// -1 when idle
    pub waypoint_index: i32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub waypoint_count: i32,

    /// PENDING | APPROACH | RECOVER | ARRIVED | SKIPPED
    pub waypoint_state: std::string::String,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::TaskStatus::default())
  }
}

impl rosidl_runtime_rs::Message for TaskStatus {
  type RmwMsg = super::msg::rmw::TaskStatus;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        mission: msg.mission.as_str().into(),
        mode: msg.mode.as_str().into(),
        waypoint_index: msg.waypoint_index,
        waypoint_count: msg.waypoint_count,
        waypoint_state: msg.waypoint_state.as_str().into(),
        budget_used_s: msg.budget_used_s,
        tries: msg.tries,
        remaining_m: msg.remaining_m,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        mission: msg.mission.as_str().into(),
        mode: msg.mode.as_str().into(),
      waypoint_index: msg.waypoint_index,
      waypoint_count: msg.waypoint_count,
        waypoint_state: msg.waypoint_state.as_str().into(),
      budget_used_s: msg.budget_used_s,
      tries: msg.tries,
      remaining_m: msg.remaining_m,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      mission: msg.mission.to_string(),
      mode: msg.mode.to_string(),
      waypoint_index: msg.waypoint_index,
      waypoint_count: msg.waypoint_count,
      waypoint_state: msg.waypoint_state.to_string(),
      budget_used_s: msg.budget_used_s,
      tries: msg.tries,
      remaining_m: msg.remaining_m,
    }
  }
}


// Corresponds to go2_msgs__msg__RecoverCmd
/// /mot_recover_cmd from task_executor to mot_recover (spec 6.3 recovery ladder). Result: event RECOVER_DONE id=.. result=..

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct RecoverCmd {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

    /// chosen by the requester, echoed in the result event
    pub id: std::string::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub action: std::string::String,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::RecoverCmd::default())
  }
}

impl rosidl_runtime_rs::Message for RecoverCmd {
  type RmwMsg = super::msg::rmw::RecoverCmd;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        id: msg.id.as_str().into(),
        action: msg.action.as_str().into(),
        value: msg.value,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        id: msg.id.as_str().into(),
        action: msg.action.as_str().into(),
      value: msg.value,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      id: msg.id.to_string(),
      action: msg.action.to_string(),
      value: msg.value,
    }
  }
}


// Corresponds to go2_msgs__msg__NavGoal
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

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct NavGoal {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub id: std::string::String,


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
    pub path_x: Vec<f64>,


    // This member is not documented.
    #[allow(missing_docs)]
    pub path_y: Vec<f64>,

}



impl Default for NavGoal {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::NavGoal::default())
  }
}

impl rosidl_runtime_rs::Message for NavGoal {
  type RmwMsg = super::msg::rmw::NavGoal;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        id: msg.id.as_str().into(),
        active: msg.active,
        x: msg.x,
        y: msg.y,
        radius_m: msg.radius_m,
        speed_pct: msg.speed_pct,
        use_yaw: msg.use_yaw,
        yaw: msg.yaw,
        follow_path: msg.follow_path,
        path_x: msg.path_x.as_slice().into(),
        path_y: msg.path_y.as_slice().into(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        id: msg.id.as_str().into(),
      active: msg.active,
      x: msg.x,
      y: msg.y,
      radius_m: msg.radius_m,
      speed_pct: msg.speed_pct,
      use_yaw: msg.use_yaw,
      yaw: msg.yaw,
      follow_path: msg.follow_path,
        path_x: msg.path_x.as_slice().into(),
        path_y: msg.path_y.as_slice().into(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      id: msg.id.to_string(),
      active: msg.active,
      x: msg.x,
      y: msg.y,
      radius_m: msg.radius_m,
      speed_pct: msg.speed_pct,
      use_yaw: msg.use_yaw,
      yaw: msg.yaw,
      follow_path: msg.follow_path,
      path_x: msg.path_x.into(),
      path_y: msg.path_y.into(),
    }
  }
}


// Corresponds to go2_msgs__msg__NavStatus
/// /mot_nav_status from mot_nav (10 Hz): what it is doing for the goal `id`.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct NavStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub id: std::string::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub state: u8,

    /// FAILED / waiting: no_map | no_pose | no_path | blocked | goal_blocked | start_blocked | ""
    pub reason: std::string::String,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::NavStatus::default())
  }
}

impl rosidl_runtime_rs::Message for NavStatus {
  type RmwMsg = super::msg::rmw::NavStatus;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        id: msg.id.as_str().into(),
        state: msg.state,
        reason: msg.reason.as_str().into(),
        remaining_m: msg.remaining_m,
        clearance_m: msg.clearance_m,
        plan_age_s: msg.plan_age_s,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        id: msg.id.as_str().into(),
      state: msg.state,
        reason: msg.reason.as_str().into(),
      remaining_m: msg.remaining_m,
      clearance_m: msg.clearance_m,
      plan_age_s: msg.plan_age_s,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      id: msg.id.to_string(),
      state: msg.state,
      reason: msg.reason.to_string(),
      remaining_m: msg.remaining_m,
      clearance_m: msg.clearance_m,
      plan_age_s: msg.plan_age_s,
    }
  }
}


