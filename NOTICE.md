# Copyright, Attribution & Modification Notice

This repository (**melonDS ES3**) is distributed under the **GNU General Public License v3.0 or later (`GPL-3.0-or-later`)**. A verbatim copy of the GNU General Public License Version 3 is provided in [`LICENSE`](LICENSE) (and in [`third_party/melonDS/LICENSE`](third_party/melonDS/LICENSE)).

## Upstream Projects & Copyright Holders

1. **melonDS DS** (`src/`, `cmake/`, `test/`, `CMakeLists.txt`, `melondsds_libretro.info.in`)
   - Upstream: https://github.com/JesseTG/melonds-ds
   - Copyright © Jesse Talavera and contributors
   - License: GNU General Public License v3.0 or later (`GPL-3.0-or-later`)

2. **melonDS** (`third_party/melonDS/`)
   - Upstream: https://github.com/melonDS-emu/melonDS
   - Copyright © Arisotura and the melonDS Team
   - License: GNU General Public License v3.0 or later (`GPL-3.0-or-later`)

3. **Reference Implementation Credit**
   - Architectural reference for OpenGL ES 3.2 Classic and Compute shader compatibility: [rafaelvcaetano/melonDS-android-lib](https://github.com/rafaelvcaetano/melonDS-android-lib) (Rafael V. Caetano, `GPL-3.0-or-later`).

## Summary of Modifications (December 2026)

In accordance with Section 5(a) of the GNU General Public License v3.0, this derivative work contains the following prominent modifications relative to upstream `melonds-ds` and `melonDS`:

- Added `OPENGL_PROFILE` CMake configuration supporting `OpenGLES32`, `OpenGLES30`, and Desktop `OpenGL` (with runtime OpenGL ES 3.2 / 3.0 fallback).
- Ported all libretro frontend shaders (`melondsds.vert`/`melondsds.frag`) and melonDS 2D (`blackmagic3`), 3D Classic, and 3D Compute GLSL shaders to run natively on OpenGL ES 3.0 / 3.2 (`#version 300 es` / `#version 320 es`).
- Updated `glsym` dynamic OpenGL ES symbol loading so the shared library has zero hard link dependencies on desktop `libGL`, `libGLESv2`, or X11.
- Fixed ARM Mali-G610 / OpenGL ES driver incompatibilities (signed `GL_INT` `ivec3` polygon attributes, `glTexStorage3D` texture cache allocation, framebuffer feedback-loop detachment in edge/fog passes, and FBO rebinding after mid-game resolution changes).
- Added bit-exact OpenGL ES 3.2 Compute renderer optimizations (`TileSize = 16` for `2x`–`8x`, exact `umulExtended` `CalcYFactorX()`, dead attribute/AA-layer skipping, and SSBO/UBO orphaning).
- Fixed upstream `GPU2D_OpenGL` extended-palette stack out-of-bounds read (`bgExtPalDirty.CheckRange(pal, 16)`) and `NonStupidBitField` zero-count shift UB.
- Added configurable core naming (`MELONDSDS_CORE_NAME` / `MELONDSDS_LIB_NAME`) defaulting to `melonDS ES3` / `melondses3_libretro` on OpenGL ES builds so the core coexists cleanly alongside upstream `melonDS DS` in RetroArch.
- Bundled the modified `melonDS` source tree under `third_party/melonDS/` and updated `cmake/FetchDependencies.cmake` to auto-detect it, alongside clean git patches in `patches/`.

Complete source diffs are provided in:
- [`patches/melonds-ds-opengles.patch`](patches/melonds-ds-opengles.patch)
- [`patches/melonDS-opengles.patch`](patches/melonDS-opengles.patch)
