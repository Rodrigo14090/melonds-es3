# Building melonDS ES3

This guide covers building **melonDS ES3** on Linux (ARM64 / x86_64), including headless Wayland and native GBM/KMS environments without X11 or XWayland.

---

## Prerequisites

### Debian / Ubuntu / Armbian (Linux ARM64 or x86_64)

```bash
sudo apt-get update
sudo apt-get install -y \
  build-essential cmake ninja-build git pkg-config \
  libgles2-mesa-dev libegl1-mesa-dev libpcap-dev
```

> **Note:** `libgles2-mesa-dev` / `libegl1-mesa-dev` are only required for OpenGL ES headers (`<GLES3/gl32.h>`, `<EGL/egl.h>`) at compile time. The resulting `.so` does **not** hard-link against `libGLESv2`, `libEGL`, `libGL`, or `libX11`; all GLES functions are loaded at runtime via RetroArch's `get_proc_address` callback.

---

## CMake Build Profiles

### 1. OpenGL ES 3.2 Release Build (Recommended — Classic + Compute + 2D)

Best for GPUs supporting OpenGL ES 3.2 (ARM Mali-G610/G52/G78, Adreno 5xx+, Panfrost, Mesa GLES 3.2):

```bash
cmake -G Ninja -S . -B build-gles32-release \
  -DCMAKE_BUILD_TYPE=Release \
  -DOPENGL_PROFILE=OpenGLES32 \
  -DENABLE_OPENGL=ON \
  -DENABLE_COMPUTE_RENDERER=ON \
  -DENABLE_JIT=ON

cmake --build build-gles32-release -j"$(nproc)"
strip --strip-unneeded build-gles32-release/src/libretro/melondses3_libretro.so
```

- Output binary: `build-gles32-release/src/libretro/melondses3_libretro.so` (~5.0 MiB stripped, `-O3`)
- Output metadata: `build-gles32-release/melondses3_libretro.info`

### 2. OpenGL ES 3.0 Build (2D + 3D Classic only, no Compute)

For older GPUs limited to OpenGL ES 3.0 / 3.1 (lacking `uimageBuffer` / ES 3.2 compute shaders):

```bash
cmake -G Ninja -S . -B build-gles30-release \
  -DCMAKE_BUILD_TYPE=Release \
  -DOPENGL_PROFILE=OpenGLES30 \
  -DENABLE_OPENGL=ON \
  -DENABLE_COMPUTE_RENDERER=OFF \
  -DENABLE_JIT=ON

cmake --build build-gles30-release -j"$(nproc)"
strip --strip-unneeded build-gles30-release/src/libretro/melondses3_libretro.so
```

### 3. Desktop OpenGL Build (with Runtime GLES 3.2 / 3.0 Fallback)

Builds a hybrid core targeting Desktop OpenGL 3.2/4.3 first and automatically falling back to OpenGL ES 3.2 / 3.0 if RetroArch runs on an ES-only driver:

```bash
cmake -G Ninja -S . -B build-gl-release \
  -DCMAKE_BUILD_TYPE=Release \
  -DOPENGL_PROFILE=OpenGL \
  -DENABLE_OPENGL=ON \
  -DENABLE_COMPUTE_RENDERER=ON \
  -DENABLE_JIT=ON

cmake --build build-gl-release -j"$(nproc)"
strip --strip-unneeded build-gl-release/src/libretro/melondsds_libretro.so
```

---

## Key CMake Options

| Option | Default (GLES builds) | Description |
|---|---|---|
| `OPENGL_PROFILE` | `OpenGL` | Graphics API profile: `OpenGLES32`, `OpenGLES30`, or `OpenGL` |
| `ENABLE_OPENGL` | `ON` | Enable hardware-accelerated OpenGL / OpenGL ES renderers |
| `ENABLE_COMPUTE_RENDERER` | `ON` (for `OpenGLES32` / `OpenGL`) | Enable melonDS's compute-shader 3D renderer |
| `ENABLE_JIT` | `ON` | Enable ARM64 / x86_64 dynamic recompiler |
| `CMAKE_BUILD_TYPE` | `RelWithDebInfo` | Use `Release` (`-O3`, no DWARF debug info) for production binaries |
| `MELONDSDS_CORE_NAME` | `"melonDS ES3"` (GLES) / `"melonDS DS"` (GL) | Sets `retro_get_system_info().library_name` and `.info` `corename` |
| `MELONDSDS_LIB_NAME` | `"melondses3_libretro"` (GLES) / `"melondsds_libretro"` (GL) | Output `.so` and `.info` base filename |
| `FETCHCONTENT_SOURCE_DIR_MELONDS` | `${CMAKE_SOURCE_DIR}/third_party/melonDS` | Auto-detected when `third_party/melonDS/` is present |

---

## Verifying the Compiled Binary

Confirm the binary has zero hard dependencies on desktop GL, GLES, or X11:

```bash
ldd build-gles32-release/src/libretro/melondses3_libretro.so
```

Expected output contains only standard C/C++ runtime libraries (`libstdc++.so.6`, `libm.so.6`, `libgcc_s.so.1`, `libc.so.6`).

---

## Wayland & GBM/KMS RetroArch Notes

- **Wayland:** Launch RetroArch with `video_driver = "glcore"` (or `"gl"`). No X11 or XWayland server is needed.
- **Native GBM/KMS (console/DRM):** Launch RetroArch with `video_context_driver = "kms"` and `video_driver = "glcore"` (or `"gl"`).
- **Coexisting with `melonDS DS`:** Because `melondses3_libretro.so` exports `library_name = "melonDS ES3"`, RetroArch isolates its core options in `config/melonDS ES3/melonDS ES3.opt` and auxiliary files in `saves/melonDS ES3/` and `system/melonDS ES3/`, while continuing to read DS BIOS/firmware from your standard `system/` directory.
