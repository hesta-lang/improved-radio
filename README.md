# Improved Radio — GTA San Andreas Android

An original, touch-first radio wheel for **GTA San Andreas Android 2.00 (ARM32)**, loaded through AML.

## Target
- GTA SA Android 2.00, 32-bit `armeabi-v7a`
- AML Core 1.3.0+
- Android_Unprotected installation
- Android NDK / GitHub Actions build

## Planned interaction
1. Double-tap the in-game horn control to request the wheel.
2. Hold and drag toward a radio station.
3. Release to confirm; canceling restores the previous station.
4. While open, show an original GTA V-inspired radial layout, softened background and reduced game time scale.
5. Restore time scale and input state whenever the wheel closes or the mod shuts down.

The visual language is original; this project does not redistribute GTA V source code, extracted textures, logos, or proprietary assets.

## Current implementation status
This milestone establishes the native ARM32 project, AML PSDK integration point, deterministic gesture/selection/animation logic, and CI build. It does **not** yet implement game-specific touch interception, RenderWare drawing, radio switching, blur, or time-scale hooks. Those require verified GTA SA 2.00 interfaces and in-game testing; guessed addresses can crash the game.

## Build
GitHub Actions builds `libImprovedRadio.so` for `armeabi-v7a` using the Android NDK and AML Plugin SDK.

## Install target (after runtime integration is completed)
```
Android_Unprotected/data/com.rockstargames.gtasa/mods/
```
Do not install this development milestone as a finished radio-wheel mod yet.

## Roadmap
- [x] ARM32 project skeleton and CI
- [x] Platform-independent double-tap and radial-selection core
- [x] Open/close animation state model
- [ ] Verified GTA SA 2.00 horn-button interception
- [ ] RenderWare radial renderer and original station artwork
- [ ] Verified radio station switching
- [ ] Safe time-scale integration and restoration
- [ ] Low-resolution blur pass with performance fallback
- [ ] Device testing on 32-bit GTA SA / AML 1.3.0+
