use std::env;
use std::fs;
use std::path::PathBuf;

fn main() {
    println!("cargo:rerun-if-env-changed=FLOATY_APK");

    if env::var("CARGO_CFG_TARGET_OS").as_deref() != Ok("android") {
        return;
    }

    let source = env::var("FLOATY_APK").expect("FLOATY_APK must point to bridge.apk");
    let output = PathBuf::from(env::var_os("OUT_DIR").unwrap());

    println!("cargo:rerun-if-changed={source}");
    println!("cargo:rerun-if-changed=src/preload.c");
    fs::copy(source, output.join("bridge.apk")).expect("failed to embed bridge.apk");

    for object in cc::Build::new()
        .file("src/preload.c")
        .warnings_into_errors(true)
        .compile_intermediates()
    {
        println!("cargo:rustc-link-arg-bin=floaty-egui={}", object.display());
    }

    println!("cargo:rustc-link-arg-bin=floaty-egui=-Wl,--export-dynamic-symbol=open");
    println!("cargo:rustc-link-arg-bin=floaty-egui=-Wl,--export-dynamic-symbol=JNI_OnLoad");
}
