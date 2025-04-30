enum StringOrInt {
    Str(String),
    Int(i32),
}

fn ownership() {
    let mut x = StringOrInt::Str("Hi!".to_string()); // Create an instance of the `Str` variant with associated string "Hi!"
    let y = &mut x; // Create a mutable alias to x

    if let StringOrInt::Str(ref insides) = x {
        // If x is a `Str`, assign its inner data to the variable `insides`
        *y = StringOrInt::Int(1); // Set `*y` to `Int(1), therefore setting `x` to `Int(1)` too
        println!("x says: {}", insides); // Uh oh!
    }
}
