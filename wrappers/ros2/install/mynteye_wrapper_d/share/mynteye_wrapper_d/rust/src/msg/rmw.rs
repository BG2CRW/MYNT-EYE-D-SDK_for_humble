#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "mynteye_wrapper_d__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__mynteye_wrapper_d__msg__Temp() -> *const std::ffi::c_void;
}

#[link(name = "mynteye_wrapper_d__rosidl_generator_c")]
extern "C" {
    fn mynteye_wrapper_d__msg__Temp__init(msg: *mut Temp) -> bool;
    fn mynteye_wrapper_d__msg__Temp__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Temp>, size: usize) -> bool;
    fn mynteye_wrapper_d__msg__Temp__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Temp>);
    fn mynteye_wrapper_d__msg__Temp__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Temp>, out_seq: *mut rosidl_runtime_rs::Sequence<Temp>) -> bool;
}

// Corresponds to mynteye_wrapper_d__msg__Temp
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Temp {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub data: f32,

}



impl Default for Temp {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !mynteye_wrapper_d__msg__Temp__init(&mut msg as *mut _) {
        panic!("Call to mynteye_wrapper_d__msg__Temp__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Temp {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mynteye_wrapper_d__msg__Temp__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mynteye_wrapper_d__msg__Temp__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mynteye_wrapper_d__msg__Temp__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Temp {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Temp where Self: Sized {
  const TYPE_NAME: &'static str = "mynteye_wrapper_d/msg/Temp";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__mynteye_wrapper_d__msg__Temp() }
  }
}


