# Quake VR on Android (the Quest)

For developers: building, installing and debugging the standalone Quest app. Players use the installer or
[docs/INSTALL.md](../docs/INSTALL.md#installing-to-a-meta-quest). The plan and the work's history are in
[docs/vr-port/QUEST_OPTIMISATIONS.md](../docs/vr-port/QUEST_OPTIMISATIONS.md). With Khronos' loader
(`QVR_OPENXR_ANDROID_DIR`) the APK is an immersive OpenXR app; `QVR_ANDROID_FLAT=1` packages the flat-panel APK (no VR
category: a 2D window on the headset, for checking files, logcat and crashes).

## What is here

- `android.cmake`: the Android settings of the top-level `CMakeLists.txt` (`ANDROID`): the engine as
  `libquakevr.so`, SDL2 built from its source as `libSDL2.so`, Vulkan 1.1, logcat, `-ffp-contract=off` on every
  target (the PC build contracts nothing either), no mimalloc, WAV and Ogg Vorbis music (stb_vorbis), no other
  codecs or curl; OpenXR when
  `QVR_OPENXR_ANDROID_DIR` names Khronos' loader AAR, unpacked (`jni/arm64-v8a/libopenxr_loader.so`, copied beside
  `libquakevr.so`; the engine's own headers, `Windows/OpenXR/include`).
- `app/`: the Gradle module: `QuakeVRActivity` (SDL2's `SDLActivity`, loading `libSDL2.so` and `libquakevr.so`; an
  `args` string extra is the command line), the manifest (Vulkan 1.1, the Quest models; no permission: the game's
  files live in the app's external files folder).
- `build_native.sh`: the two libraries with the NDK's toolchain, the SDK's CMake 3.22.1 and Ninja (no Gradle).
- `package_apk.sh`: the APK from those libraries with the SDK's build tools and the JDK alone (javac, d8, aapt2,
  zipalign, apksigner; a debug key made once): no Android Gradle Plugin download.
- `release_apk.sh`: the release APK, signed with the release key (`release-cert.sha256` is its certificate's hash);
  [RELEASING.md](../docs/vr-port/RELEASING.md) says when it is run. `check_apk.sh` checks an APK.

## Build

The tools (QUEST_OPTIMISATIONS.md section 7): JDK 17, the Android SDK (platform 34, build-tools 34.0.0, CMake 3.22.1), NDK
27.2, SDL2 2.30.x source; optionally Steam Audio's release (its `lib/android-armv8/libphonon.so`).

    source F:/QuakeVRDev/env.sh                 # JAVA_HOME, ANDROID_HOME, ANDROID_NDK_HOME, PATH
    export QVR_SDL2_DIR=F:/QuakeVRDev/SDL2-2.30.9
    export QVR_STEAMAUDIO_DIR=F:/QuakeVRDev/steamaudio/steamaudio   # optional
    export QVR_OPENXR_ANDROID_DIR=F:/QuakeVRDev/openxr/aar         # OpenXR (read at the build folder's first configure)
    Android/build_native.sh                     # build-android/libquakevr.so, build-android/sdl2/libSDL2.so
    Android/package_apk.sh                      # build-android/apk/QuakeVR.apk (+ libopenxr_loader.so)
    QVR_ANDROID_FLAT=1 Android/package_apk.sh build-android build-android/apk-flat   # the flat-panel APK

To check a development build with validation, set `QVR_ANDROID_VK_VALIDATION` to the arm64-v8a
`libVkLayer_khronos_validation.so` before packaging and launch with `-vkdebug`. Check the
`VK_DEVICE` line for `validation on`. Runtime-owned swapchain images must be visible to the
same layer as the engine. Unset the variable for a normal APK.

Gradle (the same APK; its first run downloads the Android Gradle Plugin and its dependencies from Google's Maven):
`gradle -p Android assembleRelease -PqvrSdl2Dir=F:/QuakeVRDev/SDL2-2.30.9`.

The game code (Quake/game, docs/vr-port/QC_TO_CPP.md) and its built-in progs image are compiled into libquakevr.so:
no progs.dat on the headset. A release build (`QVR_ANDROID_RELEASE=1`) is the release flavour (`QVR_NO_TESTS`: the
tests not built in; check_apk.sh checks it). The game's data is the PC's (build it on Windows).

## Install and run (needs the headset in developer mode)

    adb install -r build-android/apk/QuakeVR.apk         # install first: the app's folder is then the app's
    # (Git Bash: MSYS_NO_PATHCONV=1, or it turns /sdcard/... into a Windows path)
    D=/sdcard/Android/data/com.vittorioromeo.quakevr/files
    adb shell mkdir -p $D/id1
    adb push <your Quake>/id1/PAK0.PAK $D/id1/pak0.pak   # lower case: Android's file names are case-sensitive
    adb push <your Quake>/id1/PAK1.PAK $D/id1/pak1.pak
    tar -cf - quakevr | adb exec-in "tar -xf - -C $D"    # one stream (adb push of the folder fails part-way)
    adb shell "find $D/id1 $D/quakevr -type d -exec chgrp ext_data_rw {} + ; find $D/id1 $D/quakevr -type d -exec chmod 2777 {} + ; find $D/id1 $D/quakevr -type f -exec chmod 0666 {} +"
    adb shell am start -n com.vittorioromeo.quakevr/.QuakeVRActivity --es args "'+map e1m1'"
    adb logcat -s QuakeVR SDL VrApi             # the console, qvr_openxr.txt's lines, a crash's report; VrApi: FPS

What adb's shell pushes is the shell's: the folders need the chmod above, or the game can't write its crash reports,
configs and saves there (group ext_data_rw and mode 2777, as Setup's QuestInstaller.cs: a plain 0777 clears the
set-group-ID bit, and a later push into the folder fails "remote fchown failed"). What the game makes there is 0660 (the
system's FUSE layer, whatever the umask), unreadable to adb: the console and the OpenXR log go to logcat for that. The
quakevr folder: git's files without `xr_layers` (the PC's API layers), `doom`, `sound_tests` and the `.map` sources.
The activity adds `-game quakevr` unless the arguments have a `-game`. The flat and the VR APK share one debug key
(`build-android/debug.keystore`): `adb install -r` replaces one with the other and keeps the app's folder (an
uninstall deletes it). Unworn, the Quest sleeps after about 15 s and the app pauses (SDL blocks): `adb shell input
keyevent KEYCODE_WAKEUP` wakes it for another 15 s; anything longer needs the headset worn.

A crash writes `quakevr/crash/<date>_<time>.txt` in that folder and logcat (vr_crash.cpp; the addresses resolve with
`llvm-addr2line -f -C -e build-android/libquakevr.so 0x<offset>`, the unstripped library of the same build).
