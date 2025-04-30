use std::cell::UnsafeCell;

pub struct Counter {
    inner: UnsafeCell<i32>,
}

impl Counter {
    pub fn new() -> Self {
        return Self {
            inner: UnsafeCell::new(0),
        };
    }

    pub fn inc(&self) {
        let ptr = self.inner.get();
        unsafe {
            *ptr += 1;
        }
    }

    pub fn get(&self) -> i32 {
        return unsafe { *self.inner.get() };
    }
}

unsafe impl Sync for Counter {}

pub fn mutability() {
    let mut x = 10;
    x += 2;

    let y = 20;
    // y += 2;

    let ints = vec![1, 2, 3];
    // ints.push(4);
    // ints = vec![1, 2, 3, 4];

    double(ints);

    let counter = Counter::new();
    println!("{}", counter.get());

    let counter = std::sync::Arc::new(counter);
    let counter1 = std::sync::Arc::clone(&counter);
    let counter2 = std::sync::Arc::clone(&counter);

    let jh1 = std::thread::spawn(move || {
        for _ in 0..10_000_000 {
            counter1.inc();
        }
    });
    let jh2 = std::thread::spawn(move || {
        for _ in 0..10_000_000 {
            counter2.inc();
        }
    });

    jh1.join().unwrap();
    jh2.join().unwrap();

    println!("{}", counter.get());
}

fn double(nums: Vec<i32>) {
    for i in 0..nums.len() {
        // nums[i] *= 2;
    }
}
