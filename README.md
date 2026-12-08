# melonDS ES3 (melonDS DS — OpenGL ES 3.0 / 3.2 Port)

[![License: GPL v3+](https://img.shields.io/badge/License-GPLv3%2B-blue.svg)](LICENSE)
[![OpenGL ES](https://img.shields.io/badge/OpenGL%20ES-3.0%20%2F%203.2-brightgreen.svg)](docs/ARCHITECTURE_GLES.md)
[![Platform](https://img.shields.io/badge/Platform-Linux%20ARM64%20%7C%20Wayland%20%7C%20GBM%2FKMS-orange.svg)](docs/BUILDING.md)

**melonDS ES3** is an **OpenGL ES 3.0 / 3.2** fork of [JesseTG/melonds-ds](https://github.com/JesseTG/melonds-ds) bundled with a matching OpenGL ES-enabled [melonDS](https://github.com/melonDS-emu/melonDS) emulator core.

It brings hardware-accelerated **2D**, **3D Classic**, and **3D Compute** Nintendo DS rendering to embedded Linux and ARM SBCs (such as RK3588 / ARM Mali-G610, Adreno, Panfrost, and other OpenGL ES-only GPUs) running on **Wayland** or native **GBM/KMS** — with **zero X11, XWayland, or desktop `libGL` dependencies**.

---

## Highlights

- **Full OpenGL ES 3.2 & 3.0 Support:**
  - **2D Hardware Compositor (`blackmagic3`):** Runs natively on OpenGL ES 3.0+.
  - **3D Classic Hardware Renderer:** Runs on OpenGL ES 3.0+ with upscaling (`1x`–`8x`).
  - **3D Compute Shader Renderer:** Runs natively on OpenGL ES 3.2 (`GL_OES_texture_buffer` / ES 3.2 core `uimageBuffer` & compute shaders), delivering near bit-exact Nintendo DS hardware accuracy even when upscaled (`1x`–`4x`+).
- **Zero Hard GL/GLES/X11 Link Dependencies:** All GLES symbols are resolved dynamically through libretro's `retro_hw_render_callback::get_proc_address` (`glsym`), keeping the final stripped Release binary at **~5.0 MiB** and compatible with any Wayland or GBM/KMS RetroArch video driver (`glcore` / `gl`).
- **Independent Core Identity (`melondses3_libretro.so`):** Automatically builds with its own libretro core identifier (`melonDS ES3`) and `.info` metadata (`melondses3_libretro.info`) so RetroArch recognizes it side-by-side alongside an existing `melonDS DS` installation without colliding on core options, remaps, or subdirectories.
- **Verified on Real ARM Mali-G610 Hardware:** Validated with **0 OpenGL ES errors** across 24 distinct *Pokémon HeartGold* 3D/2D/lighting/weather/alpha/battle scenes and headless RetroArch Wayland, including Mali-specific driver fixes (signed `GL_INT` `ivec3` vertex attribute fix, `glTexStorage3D` texture cache, feedback-loop-safe FBO detachment, and runtime resolution-switch FBO rebinding).

---

## Renderer Comparison

| Renderer | Minimum API | Visual Fidelity (vs. DS Hardware) | Recommended Scale (Mali-G610) | Notes |
|---|---|---|---|---|
| **Software** | None (CPU) | Reference (`1x`) | `1x` | Accurate baseline; CPU-bound |
| **Classic OpenGL ES** | OpenGL ES 3.0 | Very good (minor subpixel edge shift on 3D quads) | `2x` | Fastest on ES 3.0-only GPUs |
| **Compute OpenGL ES** | OpenGL ES 3.2 | **Near bit-exact** (DS rasterization in compute shaders) | **`2x`** (or `1x`) | Best accuracy + `0` microstutters at `1x`/`2x` |

---

## Quick Start: Building from Source

Because our modified `melonDS` tree is bundled in `third_party/melonDS/`, `CMake` automatically picks it up with no extra forks required.

### 1. Build Pure OpenGL ES 3.2 Release Core (Recommended)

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

Build outputs:
- Core binary: `build-gles32-release/src/libretro/melondses3_libretro.so` (~5.0 MiB)
- Core info: `build-gles32-release/melondses3_libretro.info`

> See [docs/BUILDING.md](docs/BUILDING.md) for OpenGL ES 3.0 builds, Desktop GL + runtime GLES fallback builds, custom core names, and dependency installation.

---

## Installing in RetroArch

1. Copy `melondses3_libretro.so` into your RetroArch `cores/` directory.
2. Copy `melondses3_libretro.info` into your RetroArch `info/` directory (or `cores/` depending on your RetroArch config).
3. Ensure RetroArch uses a hardware video driver supporting OpenGL ES 3.2 on Wayland or KMS/GBM (`video_driver = "glcore"` or `"gl"`).
4. Load content with **Nintendo - DS (melonDS ES3)**.
5. Recommended Core Options (*Quick Menu → Core Options → Video*):
   - **OpenGL Renderer (`melonds_render_mode`):** `compute` (recommended for ES 3.2) or `opengl` (for ES 3.0)
   - **Internal Resolution (`melonds_opengl_resolution`):** `2x` (best balance of crispness and rock-solid 60 Hz pacing on Mali-G610)

---

## Performance Summary (ARM Mali-G610, Release `-O3`)

Measured across 8 representative *Pokémon HeartGold* scenes (overworld 3D, Ice Path, Lake of Rage rain, Burned Tower interior, Goldenrod City high-poly 3D, Ilex Forest alpha canopy, Ho-Oh 3D title, and Surf 3D battle FX) on native Mali-G610 GBM/EGL:

| Mode | Uncapped Avg Speed | 100% Paced Avg FPS (`59.83 Hz`) | 100% Paced 1% Low | Missed 60 Hz Deadlines |
|---|---:|---:|---:|---:|
| **Software 1x** | 2.76x (165 FPS) | 59.8 FPS | 53.4 FPS | 7 / 800 (0.9%) |
| **Classic GLES 3.2 (2x)** | 4.29x (257 FPS) | 59.8 FPS | 55.7 FPS | 4 / 800 (0.5%) |
| **Compute GLES 3.2 (1x)** | 4.28x (256 FPS) | **59.8 FPS** | **59.6 FPS** | **0 / 800 (0.0%)** |
| **Compute GLES 3.2 (2x)** | 4.26x (255 FPS) | 59.6 FPS | 55.2 FPS | 5 / 800 (0.6%) |
| **Compute GLES 3.2 (4x)** | 2.46x (147 FPS) | 59.1 FPS | 46.4 FPS | 249 / 800 (31.1%) |

Full methodology, per-scene accuracy metrics, and frametime analysis are available in [docs/VERIFICATION.md](docs/VERIFICATION.md).

---

## Documentation

- [docs/BUILDING.md](docs/BUILDING.md) — Build profiles, dependencies, CMake options, and stripping
- [docs/ARCHITECTURE_GLES.md](docs/ARCHITECTURE_GLES.md) — Technical details of the OpenGL ES 3.0 / 3.2 port & Mali-G610 fixes
- [docs/VERIFICATION.md](docs/VERIFICATION.md) — Visual accuracy metrics and performance/frametime benchmarks
- [docs/UPSTREAM_README.md](docs/UPSTREAM_README.md) — Original upstream `melonDS DS` user documentation
- [patches/](patches/) — Clean `git diff` patches against upstream `melonds-ds` and `melonDS`
- [NOTICE.md](NOTICE.md) — Attribution and GPLv3 modification notice

---

## Credits & License

This project is a derivative work of:
- **[melonDS DS](https://github.com/JesseTG/melonds-ds)** by Jesse Talavera (GPL-3.0-or-later)
- **[melonDS](https://github.com/melonDS-emu/melonDS)** by Arisotura and the melonDS Team (GPL-3.0-or-later)
- Inspired by OpenGL ES 3.2 rendering reference work in **[melonDS-android-lib](https://github.com/rafaelvcaetano/melonDS-android-lib)** by Rafael V. Caetano (GPL-3.0-or-later)

Licensed under the **GNU General Public License v3.0 or later (`GPL-3.0-or-later`)**. See [LICENSE](LICENSE) and [NOTICE.md](NOTICE.md) for complete terms and copyright attributions.
