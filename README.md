# Ultimate Mega Hack Mobile — prototype scaffold

Target: Android / Geometry Dash 2.2081.

## Status

This is a **source scaffold**, not a compiled `.geode` file. It currently
only logs when the mod loads. Cheat functions and the touch menu are not
implemented yet.

## Build without installing SDK/NDK on your PC

This project includes `.github/workflows/android-build.yml`. GitHub Actions
can run the Geode build in a cloud runner, so you do not need to install
Geode SDK, Android NDK, CMake, or Ninja locally.

1. Create a GitHub account and a new repository.
2. Upload all files from this folder to the repository (including the
   hidden `.github` folder).
3. Push/commit the files to the `main` branch, or open Actions and run
   **Build Android Geode mod** manually.
4. Open the workflow run. When it finishes successfully, download the
   `geode-build-android64` artifact.
5. The `.geode` file inside is the build output. It will only be a working
   mod after the actual gameplay features are implemented.

Workflow uses the official Geode build action:
https://github.com/geode-sdk/build-geode-mod

## Local build

If building locally later, install Geode SDK and Android NDK, set
ANDROID_NDK_ROOT, install Ninja on Windows, install Android Geode binaries,
then run `geode build -p android64`.

## Planned modules

- Player: noclip, speed control, jump/gravity controls, freeze, respawn
- Level: hitboxes, start positions, practice helpers, percentage display
- Visual: particles/glow/shake/pulse/trail toggles
- Practice: checkpoints and replay helpers
- System: FPS display, safe mode, disable-all
