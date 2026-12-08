# Hardware Verification & Benchmark Report

All visual accuracy and performance tests were executed on real **ARM Mali-G610** hardware (`OpenGL ES 3.2 v1.g24p0`, Linux `aarch64`, native `EGL_PLATFORM_GBM_KHR` without X11/XWayland) and verified end-to-end under headless **RetroArch 1.22.2 (Wayland)**.

---

## 1. Test Environment

- **GPU:** ARM Mali-G610 (`OpenGL ES 3.2 v1.g24p0-00eac0`)
- **Core Binary:** `melondses3_libretro.so` (`Release`, `-O3 -DNDEBUG`, stripped to `5.0 MiB`)
- **Display / EGL Backend:** Native GBM/EGL surfaceless + headless Weston Wayland (0 X11/XWayland)
- **GL Error Audit:** `glGetError()` checked after every rendered frame — **`0` OpenGL ES errors** across all modes, resolution transitions, and runtime renderer switches.

---

## 2. Visual Accuracy Verification (24 *Pokémon HeartGold* Scenes)

Using exact savestate replay (`--batch-state`) after pre-compiling Compute shaders, 24 distinct scenes covering every Nintendo DS 2D/3D hardware feature were rendered across `Software 1x`, `Classic GLES 3.2 (1x & 2x)`, and `Compute GLES 3.2 (1x, 2x, 4x)` and inspected visually and pixel-by-pixel against `Software 1x` (ground truth):

| # | Scene Category | Classic 1x MAE | Classic >16 px | Compute 1x MAE | Compute >16 px | GL Errors |
|---:|---|---:|---:|---:|---:|---:|
| 01 | 3D Title Screen (Ho-Oh close-up + clouds) | 4.81 | 6.75% | **2.23** | **0.49%** | 0 |
| 02 | Blackthorn City (Gym 8 Exterior 3D) | 7.61 | 14.91% | **2.35** | **1.45%** | 0 |
| 03 | Blackthorn City at Night (Dynamic 3D lighting) | 5.79 | 10.07% | **1.58** | **0.84%** | 0 |
| 04 | Ice Path (Translucent 3D ice + crystals + cave fog) | 6.57 | 15.71% | **1.10** | **0.34%** | 0 |
| 05 | Lake of Rage (Water + active 3D rain particles) | 6.38 | 13.44% | **1.73** | **0.37%** | 0 |
| 06 | Ecruteak Burned Tower Exterior (Autumn 3D trees) | 10.36 | 28.00% | **1.53** | **1.43%** | 0 |
| 07 | Burned Tower Interior (Multi-level 3D depth pit) | 5.66 | 10.21% | **0.69** | **0.25%** | 0 |
| 08 | Ecruteak Traditional Street / Dance Theater | 9.13 | 21.65% | **2.16** | **1.75%** | 0 |
| 09 | Olivine Glitter Lighthouse 3D | 9.61 | 23.26% | **2.08** | **0.98%** | 0 |
| 10 | Cianwood City Beach & Cliffs | 8.66 | 18.37% | **2.32** | **0.96%** | 0 |
| 11 | Route 41 Open Ocean Surfing (3D waves + foam) | 8.78 | 20.64% | **1.99** | **0.87%** | 0 |
| 12 | Goldenrod City Casino & Magnet Train Station | 10.19 | 20.10% | **2.21** | **1.74%** | 0 |
| 13 | Goldenrod Elevated Magnet Train Viaduct | 10.27 | 18.30% | **2.20** | **1.94%** | 0 |
| 14 | Pokéathlon Stadium Dome & Translucent Glass | 10.95 | 19.13% | **2.68** | **1.75%** | 0 |
| 15 | National Park / Pokéathlon Promenade | 8.13 | 12.07% | **1.85** | **0.94%** | 0 |
| 16 | Ilex Forest (Overhead alpha canopy shadows) | 9.13 | 26.67% | **1.58** | **0.98%** | 0 |
| 17 | New Bark Town (Spinning 3D windmills) | 8.53 | 16.66% | **2.35** | **1.10%** | 0 |
| 18 | Pokémon Center Interior (Glossy 3D floor) | 5.55 | 7.87% | **3.09** | **2.62%** | 0 |
| 19 | Violet City Plaza & Pagoda Buildings | 9.67 | 25.00% | **1.99** | **1.62%** | 0 |
| 20 | Wild Battle (Forest stage + 2D touch HUD) | 1.42 | 0.00% | **1.42** | **0.00%** | 0 |
| 21 | Wild Battle (Ocean stage + 2D touch HUD) | 1.87 | 0.00% | **1.87** | **0.00%** | 0 |
| 22 | Battle Attack FX: Surf (Translucent 3D wave) | 4.26 | 3.43% | **2.20** | **0.00%** | 0 |
| 23 | Battle Attack FX: Blizzard (Ice particles + alpha fog) | 2.93 | 0.74% | **2.56** | **0.06%** | 0 |
| 24 | HM Fly Cutscene (Crobat + layered alpha blending) | 5.78 | 7.50% | **2.16** | **0.21%** | 0 |

**Key Visual Takeaway:**
- **Zero graphical bugs** were observed in either Classic or Compute GLES 3.2: all textures, dynamic lighting, alpha overlays, cave fog, water/rain effects, and 2D touch screens render cleanly.
- **Compute GLES 3.2** matches `Software 1x` almost identically (`0.69–3.09` MAE, `<2.7%` pixels differing by `>16`), whereas **Classic GLES 3.2** exhibits the standard upstream melonDS subpixel `~0.5–1 px` texel-edge shift inherent to hardware triangle rasterization of DS 3D quads.

---

## 3. Performance Benchmarks (8 Representative Scenes)

### A. Uncapped Speed Multiplier (`FPS / 59.8261 Hz`, `Release -O3`)

180 frames timed per scene after warmup with `glFinish()` bounding the timed window:

| Scene | Software 1x | Classic 2x | Compute 1x | Compute 2x | Compute 4x |
|---|---:|---:|---:|---:|---:|
| 3D Title (Ho-Oh) | 3.03x (181) | 5.40x (323) | 4.52x (270) | 4.91x (294) | 1.89x (113) |
| Blackthorn City (Gym 8 Ext.) | 1.75x (105) | 2.50x (149) | 2.55x (153) | 2.53x (151) | 2.09x (125) |
| Ice Path (3D Ice) | 3.16x (189) | 4.56x (273) | 4.69x (281) | 4.57x (274) | 2.95x (177) |
| Lake of Rage (3D Rain) | 2.51x (150) | 3.58x (214) | 3.66x (219) | 3.63x (217) | 2.35x (141) |
| Burned Tower Interior 3D | 2.72x (163) | 3.65x (219) | 3.77x (226) | 3.72x (222) | 2.39x (143) |
| Goldenrod City (High-Poly 3D) | 2.25x (135) | 2.92x (175) | 3.09x (185) | 3.07x (184) | 1.96x (117) |
| Ilex Forest (Alpha Canopy) | 2.56x (153) | 4.34x (260) | 4.47x (267) | 4.27x (255) | 1.32x (79) |
| Battle + Surf 3D FX | 4.11x (246) | 7.36x (440) | 7.50x (449) | 7.38x (442) | 4.74x (284) |
| **Average (`Release -O3`)** | **2.76x (165)** | **4.29x (257)** | **4.28x (256)** | **4.26x (255)** | **2.46x (147)** |
| *Reference (`RelWithDebInfo -O2`)* | *2.71x (162)* | *4.32x (258)* | *4.32x (258)* | *4.19x (250)* | *2.46x (147)* |

### B. Real-Time 100% Paced Stability (`59.83 Hz` / `16.715 ms`, Per-Frame `glFinish()`)

100 real-time paced frames per scene (`800` frames per mode) measuring actual 1% lows, worst frametime spike, and missed 60 Hz deadlines:

| Mode | Avg FPS | 1% Low (Avg) | Worst Spike (`Max ms`) | Missed Deadlines (`>17.7 ms`) | Scenes w/ `0` Drops |
|---|---:|---:|---:|---:|---:|
| **Compute 1x** | **59.8** | **59.6 FPS** | **16.83 ms** | **0 / 800 (0.0%)** | **8 / 8** |
| **Classic 2x** | 59.8 | 55.7 FPS | 24.23 ms | 4 / 800 (0.5%) | 6 / 8 |
| **Compute 2x** | 59.6 | 55.2 FPS | 39.03 ms | 5 / 800 (0.6%) | **7 / 8** |
| **Software 1x** | 59.8 | 53.4 FPS | 29.43 ms | 7 / 800 (0.9%) | 6 / 8 |
| **Compute 4x** | 59.1 | 46.4 FPS | 33.81 ms | 249 / 800 (31.1%) | 2 / 8 |

### Recommendations
- **Compute 2x** is the sweet spot on ARM Mali-G610: **+54% faster than Software 1x**, crisp 2x resolution, near bit-exact DS accuracy, and 99.4% on-time frame delivery at 100% speed (7/8 scenes with `0/100` missed frames).
- **Compute 1x** achieves **0/800 missed frames** and a flat `16.72 ms` frametime across all scenes for users preferring native pixel-perfect rendering with zero stutters.
- **Compute 4x** exceeds `16.7 ms` on heavy 3D-update frames (`20–34 ms`) due to Mali-G610 fillrate limits and is best reserved for faster GPUs or less alpha-intensive scenes.
