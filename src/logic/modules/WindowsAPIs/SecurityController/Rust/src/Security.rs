pub fn is_flag_enabled(flags: u32, mask: u32) -> bool {
    mask != 0 && (flags & mask) == mask
}

pub fn count_enabled_bits(flags: u32) -> u32 {
    flags.count_ones()
}

/*
pub fn example(a: i128) -> i128 {
    println!("{}", a)
}
*/