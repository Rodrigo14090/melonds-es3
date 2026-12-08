# OpenGL ES 3.0 / 3.2 Architecture & Technical Notes

This document summarizes the architectural changes made across `melonds-ds` and `third_party/melonDS` to support native **OpenGL ES 3.0** and **OpenGL ES 3.2** rendering on embedded GPUs (verified on **ARM Mali-G610** under Wayland and GBM/KMS).

---

## 1. Build System & Dynamic Symbol Loading

- **`OPENGL_PROFILE` CMake Selection (`cmake/ConfigureFeatures.cmake`, `src/libretro/CMakeLists.txt`):**
  - Supports `OpenGLES32`, `OpenGLES30`, and `OpenGL`.
  - When building for OpenGL ES, `HAVE_OPENGLES` / `HAVE_OPENGLES3` (and `HAVE_OPENGLES32` for 3.2) are defined and only the ES headers are included — no desktop `libGL` or `libGLESv2` link flags are added.
- **Dynamic GLES Symbol Loader (`src/libretro/PlatformOGLPrivate.h`, `src/libretro/glsym_private.cpp`):**
  - Extends `libretro-common`'s `glsym` loader with OpenGL ES 3.0 / 3.2 entry points required by melonDS (`glTexStorage3D`, `glTexBuffer`, `glBindImageTexture`, `glDispatchCompute`, `glMemoryBarrier`, `glMapBufferRange`, `glDrawBuffers`, etc.).
  - Every symbol is fetched via `retro_hw_render_callback::get_proc_address` after RetroArch creates the EGL/GLES context, eliminating hard library dependencies.

---

## 2. RetroArch Context Negotiation & Runtime Fallback

In `src/libretro/render/opengl.cpp`:
- **Pure GLES builds:** Request `RETRO_HW_CONTEXT_OPENGLES_VERSION` (`3.2` when Compute is enabled, with automatic fallback to `3.0` for Classic + 2D if the driver does not expose ES 3.2).
- **Desktop GL builds:** Request Desktop OpenGL Core (`4.3` for Compute, `3.2` for Classic) and automatically fall back to OpenGL ES `3.2` / `3.0` if the frontend only provides an EGL/GLES context.
- **Compute Capability Gate:** Before activating `GPU3D_Compute`, the core validates runtime context version (`OpenGL >= 4.3` or `OpenGL ES >= 3.2`) and required texture buffer / compute image support, falling back cleanly to Classic or Software if unavailable.

---

## 3. Shader Portability (`#version 300 es` / `#version 320 es`)

All shaders across both repositories were updated for strict GLSL ES compliance while preserving full Desktop GL compatibility via preprocessor helpers in `OpenGLSupport.cpp` / `OpenGLSupport.h`:

- **Precision Qualifiers:** Added `precision highp float; precision highp int;` and explicit sampler/image precision qualifiers (`highp isampler2D`, `highp usampler2D`, `highp sampler2DArray`, `highp uimageBuffer`, etc.) required by GLSL ES 3.00 / 3.20.
- **Explicit Locations & Types:** Replaced desktop-only implicit `int`/`float` promotions (`0` → `0.0`, `1` → `1.0`, explicit `float(...)` casts) and added `OUT_LOCATION(n)` qualifiers for MRT fragment outputs (`oColor`, `oAttr`).
- **Frontend Layout Shaders (`src/libretro/glsl/melondsds.vert`, `melondsds.frag`):** Automatically select `#version 300 es` on GLES contexts and `#version 140` on Desktop GL.
- **Compute Shaders (`third_party/melonDS/src/GPU3D_Compute_shaders.h`):** Adapted to `#version 320 es` with `GL_ES` guards, matching `std140` / `std430` buffer layouts and `uimageBuffer` bindings.

---

## 4. OpenGL ES & ARM Mali-G610 Driver Compatibility Fixes

Real-hardware testing on **ARM Mali-G610 (`OpenGL ES 3.2 v1.g24p0`)** uncovered several subtle ES specification and driver issues that were fixed cleanly in `third_party/melonDS` and `melonds-ds`:

### A. Signed `ivec3` Vertex Attribute Mismatch (`GPU3D_OpenGL.cpp`, `3DRenderVS.glsl`)
- **Symptom:** On Mali-G610, Classic 3D rendered flat/untextured polygons because `glVertexAttribIPointer(3, 3, GL_UNSIGNED_INT, ...)` fed a signed `in ivec3 vPolygonAttr`, and the upper 16 bits (`capyoffset = vPolygonAttr.y >> 16`) did not sign-extend reliably to `-1` (`0xFFFF`).
- **Fix:** Changed `glVertexAttribIPointer` to `GL_INT` (`GPU3D_OpenGL.cpp`) and checked `((vPolygonAttr.y >> 16) & 0xFFFF) != 0xFFFF` in `3DRenderVS.glsl`.

### B. Immutable 3D Texture Cache Allocation (`GPU3D_TexcacheOpenGL.cpp`)
- **Symptom:** Unsized internal formats (`GL_RGBA`, `GL_RGB`) and mutable `glTexImage3D` allocations trigger `GL_INVALID_ENUM` / incomplete textures on strict OpenGL ES 3.0+ drivers.
- **Fix:** Switched all render targets and texture cache arrays to sized internal formats (`GL_RGBA8`, `GL_RGBA8UI`, `GL_DEPTH24_STENCIL8`) and `glTexStorage3D` on OpenGL ES.

### C. Framebuffer Feedback Loop in Edge/Fog Final Passes (`GPU3D_OpenGL.cpp`)
- **Symptom:** Sampling `DepthBufferTex` and `AttrBufferTex` while they remain attached to `MainFramebuffer` is undefined behavior in OpenGL ES (and causes glitches/errors on tile-based GPUs like Mali).
- **Fix:** Explicitly detach `GL_DEPTH_STENCIL_ATTACHMENT` and `GL_COLOR_ATTACHMENT1` before drawing the Edge/Fog passes (restricting `glDrawBuffers` to `GL_COLOR_ATTACHMENT0`), then reattach both immediately after.

### D. `glMapBufferRange` & `glFramebufferTexture2D`
- Replaced desktop-only `glMapBuffer` with `glMapBufferRange(..., GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_BUFFER_BIT)` and `glFramebufferTexture` with `glFramebufferTexture2D` across `GPU2D_OpenGL.cpp`, `GPU3D_OpenGL.cpp`, `GPU3D_Compute.cpp`, and `GPU_OpenGL.cpp`.

### E. Mid-Game Resolution Switch `GL_INVALID_FRAMEBUFFER_OPERATION` (`src/libretro/render/opengl.cpp`)
- **Symptom:** Changing internal resolution (`1x ↔ 2x ↔ 4x`) or switching between Classic and Compute at runtime left `GL_DRAW_FRAMEBUFFER` unbound/stale on the first frame after `ApplyRendererSettings()`, triggering `GL_INVALID_FRAMEBUFFER_OPERATION (0x506)`.
- **Fix:** Ensured `InitFrameState()` calls `BindState()` after applying updated renderer settings so all FBO attachments and viewport state are re-established cleanly before rendering.

---

## 5. Bit-Exact OpenGL ES 3.2 Compute Renderer Optimizations

Profiling `GPU3D_Compute` pass-by-pass on **ARM Mali-G610** showed ~60% of GPU time in `Rasterise` and ~18% in `DepthBlend`. Four **100% bit-exact (`MAE = 0.000000`, 0 differing pixels)** optimizations were implemented in `third_party/melonDS/src/GPU3D_Compute.cpp` and `src/GPU3D_Compute_shaders.h`:

1. **`TileSize = 16` for `ScaleFactor 2..8`:** Increases workgroup size from `8×8` to `16×16` (`256` threads/workgroup) at `2x`–`8x` scales (with `MaxWorkTiles = TilesPerLine * TileLines * 24` when `TileSize >= 16`), improving Mali-G610 warp occupancy and reducing binning/work-list overhead.
2. **Exact Float + 1-Step `umulExtended` `CalcYFactorX()`:** Replaces the iterative 64-bit software division (`Div64_32_32`) and `startTable[256]` lookup across all 16 `Rasterise` compute shaders with a fast float reciprocal estimate refined by a single exact `umulExtended` integer correction step, producing identical bit-for-bit interpolants.
3. **Dead Attribute & Anti-Aliasing Layer Skipping:** Skips `AttrTiles` writes/reads when `(DispCnt & 0x30U) == 0U` (neither Edge Marking nor Fog enabled) and skips 2nd-layer `FinalTileMemory` writes/reads when anti-aliasing is disabled.
4. **SSBO / UBO Buffer Orphaning:** Calls `glBufferData(..., nullptr, GL_STREAM_DRAW)` before `glBufferSubData` on `YSpanSetupMemory`, `RenderPolygonMemory`, and `MetaUniformMemory` to avoid implicit driver synchronization stalls on in-flight frames (intentionally omitting `YSpanIndicesTextureMemory`, whose `GL_TEXTURE_BUFFER` binding must remain intact).

---

## 6. Upstream `GPU2D_OpenGL` Extended-Palette Stack OOB & `NonStupidBitField` UB Fix

Real-world testing of *New Super Mario Bros.* on Ubuntu 24.04 (`GCC 13.3` / `glibc 2.39`) exposed a severe `0.22x` (`~13 FPS`) slowdown in both Classic and Compute GLES whenever the bottom screen was turned off (New Game intro cutscene and black-background `World 1-1` level intro), while Software remained at full speed and `GCC 15.2` masked the issue:

- **Root Cause (`GPU2D_OpenGL.cpp` line 652):** `GLRenderer2D::UpdateAndRender()` called `bgExtPalDirty.CheckRange(pal, pal + 16)` on a `NonStupidBitField<64>` (which has only one 64-bit word, `Data[0]`). Because `CheckRange(startBit, bitsCount)` takes a **count** (`16`) rather than an end index, extended palette slots `2` (`pal = 32`) and `3` (`pal = 48`) passed `bitsCount = 48 / 64` (`endBit = 80 / 112`), causing an **out-of-bounds stack read of `bgExtPalDirty.Data[1]`**.
- **Why it triggered specifically when the bottom screen was off on GCC 13:** GCC 13 placed Engine B's uninitialized temporary `_bgDirty` immediately after `bgExtPalDirty` on the stack (`[sp + 0xd0]`). When Engine B was active (`screenon == true`), `DeriveState()` overwrote `[sp + 0xd0]` with `0` on each scanline; when Engine B was off (`screenon == false`), non-zero stack data remained at `[sp + 0xd0]`, making Engine A believe BG extended palettes changed on **all 192 scanlines** and triggering 192 `PrerenderLayer` + `DoRenderSprites` + `RenderScreen` flushes per frame.
- **Additional `NonStupidBitField` UB Fix (`NonStupidBitfield.h`):** Added `if (bitsCount == 0)` early returns in `SetRange()` and `CheckRange()` (plus `rangeinfo[r+1] == 0` guard in `GPU2D_OpenGL.cpp`) to prevent undefined `>> 64` shifts on ARM64 when checking unconfigured BG layers.
