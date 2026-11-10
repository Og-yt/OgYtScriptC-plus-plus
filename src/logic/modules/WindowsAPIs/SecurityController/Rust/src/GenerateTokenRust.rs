#[unsafe(no_mangle)]
pub unsafe extern "C" fn GenerateTokenRust(
    buffer: *mut u8,
    len: usize,
) -> bool {
    if len == 0 {
        return true;
    }

    if buffer.is_null() {
        return false;
    }

    let output = unsafe {
        std::slice::from_raw_parts_mut(buffer, len)
    };

    getrandom::getrandom(output).is_ok()
}