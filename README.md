# Improved Radio — GTA San Andreas Android

An original touch-first radio wheel for **GTA San Andreas Android 2.00 (ARM32)**, loaded through AML.

## Target
- GTA SA Android 2.00, 32-bit `armeabi-v7a`
- AML Core 1.3.0+
- Android_Unprotected installation
- Android NDK r27c / GitHub Actions

## Current functionality
- Double-press detection is connected to the game's `CPad::HornJustDown` input through the Plugin-SDK game-process event.
- A fallback on-screen RADIO button can open the wheel.
- Drag selection across 13 entries: the 11 broadcast stations, User Tracks, and Radio Off.
- Release confirms the highlighted entry through `CAudioEngine::RetuneRadio`.
- Open/close animation and a dimmed overlay are drawn through the template's RenderWare ImGui backend.
- The wheel restores its transient state during RenderWare shutdown and mod unload.

## Known limitations
- The overlay is dimmed, **not blurred**. A real blur requires a safe RenderWare framebuffer capture/pass and a device performance fallback.
- Slow motion is not active. The wheel's time-scale request is not connected to the game's timer because no verified timer-write integration has been added.
- The horn input hook uses the PSDK's resolved `CPad::HornJustDown` method; exact behavior and event ordering still require in-game testing on GTA SA 2.00 ARM32.
- The UI currently uses original text labels and shapes; no station logos or extracted GTA V assets are included.
- CI proves compilation and host logic tests, not runtime stability on the phone.

## Build
GitHub Actions builds `libImprovedRadio.so` for `armeabi-v7a` and uploads it as the `ImprovedRadio-ARM32` artifact.

## Install location
After downloading the artifact:
```
Android_Unprotected/data/com.rockstargames.gtasa/mods/
```
Use the 32-bit library only. Keep a backup of the current mod folder before testing.

## Roadmap
- [x] ARM32 project skeleton and CI
- [x] Platform-independent double-tap and radial-selection core
- [x] RenderWare ImGui wheel drawing
- [x] Horn double-press hook via CPad
- [x] Radio station retune through CAudioEngine
- [ ] Verify touch event ordering and station IDs in-game
- [ ] Real low-resolution blur pass with performance fallback
- [ ] Safe game time-scale integration and restoration
- [ ] Device testing on GTA SA Android 2.00 / AML Core 1.3.0+
