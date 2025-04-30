fn default() {
    return Default::default();
}

pub fn defaults() {
    window_open2(WindowOpenOptions {
        width: 200,
        ..default()
    });
}

fn window_open(width: i32, height: i32, style: String, visible: bool) {}

#[derive(Default, Debug)]
struct WindowOpenOptions {
    width: i32,
    height: i32,
    style: String,
    visible: bool,
}
fn window_open2(opts: WindowOpenOptions) {}
