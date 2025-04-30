#![allow(clippy::needless_return)]

mod mutability;
mod null;
mod ownership;

fn main() {
    mutability::mutability();
    println!("Hello, world!");
}
