fn null() {
    let x: *const () = std::ptr::null();
    let y: *mut () = std::ptr::null_mut();
    let z: &Option<()> = &None;
}
