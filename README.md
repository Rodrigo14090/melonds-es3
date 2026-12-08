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
- **Zero Hard GL/GLES/X11 Link Dependencies:** All GLES symbols are resolved dynamically through libretro's `retro_hw_render_callback::get_proc_address` (`glsym`), keeping the final stripped Release binary at **~4.8 MiB** and compatible with any Wayland or GBM/KMS RetroArch video driver (`glcore` / `gl`).
- **Bit-Exact Compute GLES 3.2 Optimizations (`MAE = 0.000000`):** Tile sizing (`16×16` for `2x`–`8x`), exact `umulExtended` `CalcYFactorX()`, dead attribute/AA layer skipping, and SSBO/UBO buffer orphaning deliver **+33% to +44% higher Compute FPS** on Mali-G610 (*Mario Kart DS* `3x`: `91.1 → 121.0 FPS`, `4x`: `65.0 → 93.5 FPS`; *Pokémon HeartGold* `4x` frame drops cut from `25.6% → 0.4%`) with **zero pixel difference**.
- **2D Extended-Palette OOB Fix (`GPU2D_OpenGL.cpp`):** Fixed an upstream stack out-of-bounds read (`bgExtPalDirty.CheckRange(pal, pal + 16)` → `CheckRange(pal, 16)`) and `NonStupidBitField` `bitsCount == 0` shift UB that caused severe `0.22x` slowdowns (192 per-scanline flushes/frame) on GCC 13 / Ubuntu 24.04 in *New Super Mario Bros.* and other extended-palette 2D titles whenever one screen was off.
- **Independent Core Identity (`melondses3_libretro.so`):** Automatically builds with its own libretro core identifier (`melonDS ES3`) and `.info` metadata (`melondses3_libretro.info`) so RetroArch recognizes it side-by-side alongside an existing `melonDS DS` installation without colliding on core options, remaps, or subdirectories.
- **Verified on Real ARM Mali-G610 Hardware:** Validated with **0 OpenGL ES errors** across 24 *Pokémon HeartGold* scenes, *Mario Kart DS*, *New Super Mario Bros.*, and headless RetroArch Wayland, including Mali-specific driver fixes (signed `GL_INT` `ivec3` vertex attribute fix, `glTexStorage3D` texture cache, feedback-loop-safe FBO detachment, and runtime resolution-switch FBO rebinding).

---

## Renderer Comparison

| Renderer | Minimum API | Visual Fidelity (vs. DS Hardware) | Recommended Scale (Mali-G610) | Notes |
|---|---|---|---|---|
| **Software** | None (CPU) | Reference (`1x`) | `1x` | Accurate baseline; CPU-bound |
| **Classic OpenGL ES** | OpenGL ES 3.0 | Very good (minor subpixel edge shift on 3D quads) | `2x` | Fastest on ES 3.0-only GPUs |
| **Compute OpenGL ES** | OpenGL ES 3.2 | **Near bit-exact** (DS rasterization in compute shaders) | **`2x`–`3x`** (even `4x` in many titles) | Best accuracy + optimized `16×16` tiles & `umulExtended` rasterizer |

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
   - **Internal Resolution (`melonds_opengl_resolution`):** `2x`–`3x` (rock-solid 60 Hz pacing on Mali-G610; `4x` also runs above 60 FPS in *Mario Kart DS*, *New Super Mario Bros.*, and most *HeartGold* scenes)

> **Precompiled Releases:** Grab the latest Linux `aarch64` builds from [GitHub Releases](https://github.com/Rodrigo14090/melonds-es3/releases): the primary `melondses3_libretro.so` is compiled against Ubuntu 24.04 (`glibc 2.39`, max symbol `GLIBC_2.38`) and runs on **Ubuntu 24.04+, Ubuntu 26.04, Debian 13+, and Armbian Noble**; a native Ubuntu 26.04 (`glibc 2.43` / GCC 15.2) build is also provided.

---

## Performance Summary (ARM Mali-G610, Release `-O3`)

Measured across 8 representative *Pokémon HeartGold* scenes (overworld 3D, Ice Path, Lake of Rage rain, Burned Tower interior, Goldenrod City high-poly 3D, Ilex Forest alpha canopy, Ho-Oh 3D title, and Surf 3D battle FX) on native Mali-G610 GBM/EGL:

| Mode | Uncapped Avg Speed | 100% Paced Avg FPS (`59.83 Hz`) | 100% Paced 1% Low | Missed 60 Hz Deadlines |
|---|---:|---:|---:|---:|
| **Software 1x** | 2.76x (165 FPS) | 59.8 FPS | 53.4 FPS | 7 / 800 (0.9%) |
| **Classic GLES 3.2 (2x)** | 4.29x (257 FPS) | 59.8 FPS | 55.7 FPS | 4 / 800 (0.5%) |
| **Compute GLES 3.2 (1x)** | 4.28x (256 FPS) | **59.8 FPS** | **59.6 FPS** | **0 / 800 (0.0%)** |
| **Compute GLES 3.2 (2x)** | 4.26x (255 FPS) | 59.6 FPS | 55.2 FPS | 5 / 800 (0.6%) |
| **Compute GLES 3.2 (4x)** *(pre-opt → optimized)* | 2.46x → **3.2x+** | 59.1 → **59.8 FPS** | 46.4 → **58+ FPS** | 25.6% → **0.4%** |

### Multi-Game Compute & 2D Fix Highlights (ARM Mali-G610, `glibc 2.39` Release `-O3`)

| Title & Scene | Mode | Before | After | Result |
|---|---|---:|---:|---|
| *Mario Kart DS* (3D races) | Compute `3x` | 91.1 FPS (1.52x) | **121.0 FPS (2.02x)** | **+32.8%**, `0/720` drops, `MAE = 0.000000` |
| *Mario Kart DS* (3D races) | Compute `4x` | 65.0 FPS (1.09x) | **93.5 FPS (1.56x)** | **+43.8%**, `MAE = 0.000000` |
| *New Super Mario Bros.* (New Game Intro) | Classic `2x` / Compute `4x` | 13.1 FPS (`0.22x`) | **149.5 / 149.7 FPS (`2.50x`)** | **11.4× speedup** (`GPU2D` OOB fix) |
| *New Super Mario Bros.* (`World 1-1` 2D Intro) | Classic `2x` / Compute `4x` | 13.3 FPS (`0.22x`) | **214.7 / 216.5 FPS (`3.62x`)** | **16.3× speedup** (`GPU2D` OOB fix) |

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
