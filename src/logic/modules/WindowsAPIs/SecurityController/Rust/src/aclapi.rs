
use std::ffi::{c_void, OsStr};
use std::os::windows::ffi::OsStrExt;
use std::ptr::{null_mut};

use windows_sys::Win32::Foundation::{
    LocalFree, ERROR_INVALID_PARAMETER,
};

use windows_sys::Win32::Security::{
    ACL, PSECURITY_DESCRIPTOR, PSID,
    OWNER_SECURITY_INFORMATION,
    DACL_SECURITY_INFORMATION,
};

use windows_sys::Win32::Security::Authorization::{
    GetNamedSecurityInfoW,
    SE_FILE_OBJECT,
};

#[repr(C)]
pub struct OgYtAclInfo {
    pub has_owner: i32,
    pub has_dacl: i32,
}

// LocalFreeで解放するためのRAIIラッパー
struct SecurityDescriptor(PSECURITY_DESCRIPTOR);

impl Drop for SecurityDescriptor {
    fn drop(&mut self) {
        if !self.0.is_null() {
            unsafe {
                LocalFree(self.0 as *mut c_void);
            }
        }
    }
}

pub fn query_file_acl(
    path: &OsStr,
) -> Result<OgYtAclInfo, u32> {
    let wide: Vec<u16> = path
        .encode_wide()
        .chain(Some(0))
        .collect();

    let mut owner: PSID = null_mut();
    let mut dacl: *mut ACL = null_mut();
    let mut descriptor: PSECURITY_DESCRIPTOR =
        null_mut();

    let result = unsafe {
        GetNamedSecurityInfoW(
            wide.as_ptr(),
            SE_FILE_OBJECT,
            OWNER_SECURITY_INFORMATION
                | DACL_SECURITY_INFORMATION,
            &mut owner,
            null_mut(),
            &mut dacl,
            null_mut(),
            &mut descriptor,
        )
    };

    let _guard = SecurityDescriptor(descriptor);

    if result != 0 {
        return Err(result);
    }

    Ok(OgYtAclInfo {
        has_owner: (!owner.is_null()) as i32,
        has_dacl: (!dacl.is_null()) as i32,
    })
}
