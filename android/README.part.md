## Android

Via Gradle + CMake (`android/`). raylib 6.2 is downloaded and compiled on the
first build (it uses the same `raylib.cmake` as the desktop build); `src/` and
`resources/` are the same as on desktop.

Requires Android Studio with **NDK 27.0.12077973** and **CMake 4.1.2** (or
another >= 3.25), installed in the SDK Manager (SDK Tools > Show Package
Details). The `CMakeLists.txt` asks for CMake 3.25+, and Android Studio's default
(3.22.1) will not work. To use another version, adjust `ndkVersion` and
`version` in `android/app/build.gradle`.

- Android Studio: open the `android/` folder and Build > Build APK(s), or Run
  with the phone connected.
- Terminal: `cmake --build --preset linux-debug --target android` produces the
  APK in `android/app/build/outputs/apk/debug/`; `--target android-install`
  installs it on the connected device. Requires `gradle` 9.6+ in the PATH (or
  `-DGRADLE=<path>` when configuring).

The setup already fills in the app name (`android:label`), `rootProject.name`
and an id of the form `com.example.<name>`. Before publishing, change the
`com.example` part of `namespace` and `applicationId` in
`android/app/build.gradle`.
