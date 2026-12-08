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
