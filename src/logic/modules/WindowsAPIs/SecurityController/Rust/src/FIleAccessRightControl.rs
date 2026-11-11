use std::fs::OpenOptions;
use std::os::windows::fs::OpenOptionsExt;

fn main() -> std::io::Result<()> {
    let file = OpenOptions::new()
        .read(true)
        .share_mode(0)
        .open("security.dat")?;

    println!("File opened successfully");
    Ok(())
}