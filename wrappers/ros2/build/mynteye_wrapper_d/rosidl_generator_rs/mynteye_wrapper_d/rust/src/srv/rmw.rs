#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



#[link(name = "mynteye_wrapper_d__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__mynteye_wrapper_d__srv__GetParams_Request() -> *const std::ffi::c_void;
}

#[link(name = "mynteye_wrapper_d__rosidl_generator_c")]
extern "C" {
    fn mynteye_wrapper_d__srv__GetParams_Request__init(msg: *mut GetParams_Request) -> bool;
    fn mynteye_wrapper_d__srv__GetParams_Request__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<GetParams_Request>, size: usize) -> bool;
    fn mynteye_wrapper_d__srv__GetParams_Request__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<GetParams_Request>);
    fn mynteye_wrapper_d__srv__GetParams_Request__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<GetParams_Request>, out_seq: *mut rosidl_runtime_rs::Sequence<GetParams_Request>) -> bool;
}

// Corresponds to mynteye_wrapper_d__srv__GetParams_Request
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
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
    unsafe {
      let mut msg = std::mem::zeroed();
      if !mynteye_wrapper_d__srv__GetParams_Request__init(&mut msg as *mut _) {
        panic!("Call to mynteye_wrapper_d__srv__GetParams_Request__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for GetParams_Request {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mynteye_wrapper_d__srv__GetParams_Request__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mynteye_wrapper_d__srv__GetParams_Request__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mynteye_wrapper_d__srv__GetParams_Request__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for GetParams_Request {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for GetParams_Request where Self: Sized {
  const TYPE_NAME: &'static str = "mynteye_wrapper_d/srv/GetParams_Request";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__mynteye_wrapper_d__srv__GetParams_Request() }
  }
}


#[link(name = "mynteye_wrapper_d__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__mynteye_wrapper_d__srv__GetParams_Response() -> *const std::ffi::c_void;
}

#[link(name = "mynteye_wrapper_d__rosidl_generator_c")]
extern "C" {
    fn mynteye_wrapper_d__srv__GetParams_Response__init(msg: *mut GetParams_Response) -> bool;
    fn mynteye_wrapper_d__srv__GetParams_Response__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<GetParams_Response>, size: usize) -> bool;
    fn mynteye_wrapper_d__srv__GetParams_Response__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<GetParams_Response>);
    fn mynteye_wrapper_d__srv__GetParams_Response__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<GetParams_Response>, out_seq: *mut rosidl_runtime_rs::Sequence<GetParams_Response>) -> bool;
}

// Corresponds to mynteye_wrapper_d__srv__GetParams_Response
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct GetParams_Response {

    // This member is not documented.
    #[allow(missing_docs)]
    pub value: rosidl_runtime_rs::String,

}



impl Default for GetParams_Response {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !mynteye_wrapper_d__srv__GetParams_Response__init(&mut msg as *mut _) {
        panic!("Call to mynteye_wrapper_d__srv__GetParams_Response__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for GetParams_Response {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mynteye_wrapper_d__srv__GetParams_Response__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mynteye_wrapper_d__srv__GetParams_Response__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mynteye_wrapper_d__srv__GetParams_Response__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for GetParams_Response {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for GetParams_Response where Self: Sized {
  const TYPE_NAME: &'static str = "mynteye_wrapper_d/srv/GetParams_Response";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__mynteye_wrapper_d__srv__GetParams_Response() }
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


