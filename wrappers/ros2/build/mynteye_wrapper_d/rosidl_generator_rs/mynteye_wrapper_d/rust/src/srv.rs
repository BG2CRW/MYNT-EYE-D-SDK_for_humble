#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};




// Corresponds to mynteye_wrapper_d__srv__GetParams_Request

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct GetParams_Request {

    // This member is not documented.
    #[allow(missing_docs)]
    pub key: u32,

}

impl GetParams_Request {

    // This constant is not documented.
    #[allow(missing_docs)]
    pub const IMG_INTRINSICS: u32 = 0;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const IMG_EXTRINSICS_RTOL: u32 = 1;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const IMU_INTRINSICS: u32 = 2;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const IMU_EXTRINSICS: u32 = 3;

}


impl Default for GetParams_Request {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::GetParams_Request::default())
  }
}

impl rosidl_runtime_rs::Message for GetParams_Request {
  type RmwMsg = super::srv::rmw::GetParams_Request;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        key: msg.key,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      key: msg.key,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      key: msg.key,
    }
  }
}


// Corresponds to mynteye_wrapper_d__srv__GetParams_Response

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct GetParams_Response {

    // This member is not documented.
    #[allow(missing_docs)]
    pub value: std::string::String,

}



impl Default for GetParams_Response {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::GetParams_Response::default())
  }
}

impl rosidl_runtime_rs::Message for GetParams_Response {
  type RmwMsg = super::srv::rmw::GetParams_Response;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        value: msg.value.as_str().into(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        value: msg.value.as_str().into(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      value: msg.value.to_string(),
    }
  }
}






#[link(name = "mynteye_wrapper_d__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_service_type_support_handle__mynteye_wrapper_d__srv__GetParams() -> *const std::ffi::c_void;
}

// Corresponds to mynteye_wrapper_d__srv__GetParams
#[allow(missing_docs, non_camel_case_types)]
pub struct GetParams;

impl rosidl_runtime_rs::Service for GetParams {
    type Request = GetParams_Request;
    type Response = GetParams_Response;

    fn get_type_support() -> *const std::ffi::c_void {
        // SAFETY: No preconditions for this function.
        unsafe { rosidl_typesupport_c__get_service_type_support_handle__mynteye_wrapper_d__srv__GetParams() }
    }
}


