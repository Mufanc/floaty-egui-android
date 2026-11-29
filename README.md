# floaty-egui-android

A standalone egui overlay demo for arm64 Android. The overlay stays centered
as the display rotates and appears above other apps. Run it from ADB shell
as a single executable.

## Build

- [JDK 17 or later](https://developer.android.com/build/releases/agp-9-4-0-release-notes#compatibility)
- Android SDK Platform 36 and NDK `29.0.14206865`, with `ANDROID_HOME` set to the SDK directory
- Rust with the `aarch64-linux-android` target

```sh
./gradlew :bridge:buildNative
```

## Run

```sh
adb push target/aarch64-linux-android/release/floaty-egui /data/local/tmp/floaty-egui
adb shell 'chmod 755 /data/local/tmp/floaty-egui && /data/local/tmp/floaty-egui'
```

Pass `--hide-from-screenshots` to keep the overlay visible on the device while
omitting it from screenshots and screen recordings.

## Acknowledgments

Thanks to [enenH/AndroidNativeDrawPlus](https://github.com/enenH/AndroidNativeDrawPlus) for serving as a reference for this project.
