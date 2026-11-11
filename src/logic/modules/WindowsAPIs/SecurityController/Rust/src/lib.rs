mod aclapi;
#[path = "SecureCompareRust.rs"]
pub mod secure_compare_rust;

#[path = "FileAccessRightControl.rs"]
mod file_access_right_control;

use std::ffi::OsString;
use std::os::windows::ffi::OsStringExt;
use std::slice;

use aclapi::{OgYtAclInfo, query_file_acl};

#[unsafe(no_mangle)]
pub unsafe extern "C" fn ogyt_get_file_acl(
    path: *const u16,
    path_len: usize,
    output: *mut OgYtAclInfo,
) -> u32 {
    const INVALID_PARAMETER: u32 = 87;

    if path.is_null() || output.is_null() || path_len == 0 || path_len > 32767 {
        return INVALID_PARAMETER;
    }

    let path_slice = unsafe { slice::from_raw_parts(path, path_len) };

    if path_slice.contains(&0) {
        return INVALID_PARAMETER;
    }

    let os_path = OsString::from_wide(path_slice);

    match query_file_acl(&os_path) {
        Ok(info) => {
            unsafe {
                *output = info;
            }

            0
        }

        Err(error) => error,
    }
}
