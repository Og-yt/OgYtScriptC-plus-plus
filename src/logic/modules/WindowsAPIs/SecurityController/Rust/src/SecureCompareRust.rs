use subtle::ConstantTimeEq;

#[unsafe(no_mangle)]
pub unsafe extern "C" fn SecureCompareRust(
    a: *const u8,
    b: *const u8,
    len: usize,
) -> bool {
    if len == 0 {
        return true
    }

    if a.is_null() || b.is_null() {
        return false
    }

    let left = unsafe {
        std::slice::from_raw_parts(a, len)
    };
    let right = unsafe {
        std::slice::from_raw_parts(b, len)
    };

    bool::from(left.ct_eq(right))
}