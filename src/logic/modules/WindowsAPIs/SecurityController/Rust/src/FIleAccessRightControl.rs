use core::ffi::c_void;
use std::slice;

use windows_sys::Win32::Foundation::{ERROR_INVALID_PARAMETER, GetLastError, LocalFree};
use windows_sys::Win32::Security::Authorization::{
    ConvertStringSidToSidW, EXPLICIT_ACCESS_W, GRANT_ACCESS, GetNamedSecurityInfoW, SE_FILE_OBJECT,
    SetEntriesInAclW, SetNamedSecurityInfoW, TRUSTEE_IS_SID, TRUSTEE_IS_USER, TRUSTEE_W,
};
use windows_sys::Win32::Security::{
    ACL, DACL_SECURITY_INFORMATION, NO_INHERITANCE, PSECURITY_DESCRIPTOR, PSID,
};

struct LocalAllocation(*mut c_void);

impl Drop for LocalAllocation {
    fn drop(&mut self) {
        if !self.0.is_null() {
            unsafe {
                LocalFree(self.0);
            }
        }
    }
}

/// Caller must provide valid UTF-16 buffers for the specified lengths.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn FileAccessRightControl(
    path: *const u16,
    path_len: usize,
    sid_string: *const u16,
    sid_len: usize,
    access_mask: u32,
) -> u32 {
    if path.is_null()
        || sid_string.is_null()
        || path_len == 0
        || path_len > 32767
        || sid_len == 0
        || sid_len > 256
        || access_mask == 0
    {
        return ERROR_INVALID_PARAMETER;
    }

    let path_slice = unsafe { slice::from_raw_parts(path, path_len) };
    let sid_slice = unsafe { slice::from_raw_parts(sid_string, sid_len) };
    if path_slice.contains(&0) || sid_slice.contains(&0) {
        return ERROR_INVALID_PARAMETER;
    }

    let mut path_wide = Vec::with_capacity(path_len + 1);
    path_wide.extend_from_slice(path_slice);
    path_wide.push(0);

    let mut sid_wide = Vec::with_capacity(sid_len + 1);
    sid_wide.extend_from_slice(sid_slice);
    sid_wide.push(0);

    let mut trustee_sid: PSID = std::ptr::null_mut();
    if unsafe { ConvertStringSidToSidW(sid_wide.as_ptr(), &mut trustee_sid) } == 0 {
        return unsafe { GetLastError() };
    }
    let _sid_guard = LocalAllocation(trustee_sid.cast());

    let mut dacl: *mut ACL = std::ptr::null_mut();
    let mut descriptor: PSECURITY_DESCRIPTOR = std::ptr::null_mut();
    let result = unsafe {
        GetNamedSecurityInfoW(
            path_wide.as_ptr(),
            SE_FILE_OBJECT,
            DACL_SECURITY_INFORMATION,
            std::ptr::null_mut(),
            std::ptr::null_mut(),
            &mut dacl,
            std::ptr::null_mut(),
            &mut descriptor,
        )
    };

    if result != 0 {
        return result;
    }
    let _descriptor_guard = LocalAllocation(descriptor.cast());

    // A null DACL already allows all access, so no additional allow ACE is needed.
    if dacl.is_null() {
        return 0;
    }

    let entry = EXPLICIT_ACCESS_W {
        grfAccessPermissions: access_mask,
        grfAccessMode: GRANT_ACCESS,
        grfInheritance: NO_INHERITANCE,
        Trustee: TRUSTEE_W {
            TrusteeForm: TRUSTEE_IS_SID,
            TrusteeType: TRUSTEE_IS_USER,
            ptstrName: trustee_sid.cast(),
            ..Default::default()
        },
    };

    let mut updated_dacl: *mut ACL = std::ptr::null_mut();
    let result = unsafe { SetEntriesInAclW(1, &entry, dacl, &mut updated_dacl) };
    if result != 0 {
        return result;
    }
    let _updated_dacl_guard = LocalAllocation(updated_dacl.cast());

    unsafe {
        SetNamedSecurityInfoW(
            path_wide.as_ptr(),
            SE_FILE_OBJECT,
            DACL_SECURITY_INFORMATION,
            std::ptr::null_mut(),
            std::ptr::null_mut(),
            updated_dacl,
            std::ptr::null_mut(),
        )
    }
}
