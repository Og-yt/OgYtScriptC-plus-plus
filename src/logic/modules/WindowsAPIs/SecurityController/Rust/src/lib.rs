mod security;

#[unsafe(no_mangle)]
pub extern "C" fn ogyt_security_has_flag(flags: u32, mask: u32) -> i32 {
    if security::is_flag_enabled(flags, mask) {
        1
    } else {
        0
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn ogyt_security_count_bits(flags: u32) -> u32 {
    security::count_enabled_bits(flags)
}