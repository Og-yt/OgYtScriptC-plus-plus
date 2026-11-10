use zeroize::Zeroize;

#[unsafe(no_mangle)]
pub unsafe extern "C" fn SecureZeroRust(
    buffer: *mut u8,
    len: usize,
) -> bool {
    if len == 0 {
        return true;
    }

    if buffer.is_null() {
        return false;
    }

    let data = unsafe {
        std::slice::from_raw_parts_mut(buffer, len)
    };

    data.zeroize();
    true
}