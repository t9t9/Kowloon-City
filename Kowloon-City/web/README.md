# Kowloon Walled City for the browser

[Play on GitHub Pages](https://t9t9.github.io/Kowloon-City/)

## Run the existing web build

From the repository root run `python -m http.server 8756 --bind 127.0.0.1 --directory docs`. Open http://127.0.0.1:8756/ in a hardware-accelerated WebGL 2 browser. The game uses relative URLs, WebAssembly, Web Audio, ES2022, Web Workers and native gzip DecompressionStream. Audio and pointer capture begin with a user gesture. Drag to look if your browser blocks pointer capture. On touchscreens use the left stick, right drag, jump and menu controls.

## Rebuild and test

Run these commands from the repository root with a current Node.js LTS, npm and an installed Chrome.

```sh
cd Kowloon-City/web
npm ci
node build.cjs
cd ..
node --test ../Engine/Render/web/engine.test.mjs
python -m http.server 8756 --bind 127.0.0.1 --directory web/dist
```

In another terminal in `Kowloon-City`, run `node web/test.cjs` for Chrome smoke tests or `node web/capture.cjs` for screenshots and a 1080p WebM capture. Both accept a server URL as the first argument. The clean build reuses packed game data from `docs`. Bundle files live in `web/dist`. Copy its **contents**, including .nojekyll, to the repository's `docs` to stage a Pages update. Exclude unused numbered cell files if the world layout changes.

The native game sources live in `Kowloon-City/src` and `Kowloon-City/Godot`. Shared modules are under `Engine`. The Windows build requires Python 3.11+, Rust MSVC, VS 2022 C++ Build Tools and the Windows SDK. From `Kowloon-City` run `build.cmd` for the standard build. The setup script fetches pinned Godot 4.8 tools, export templates and godot-cpp. The optional RTX build has its own SDK and engine build requirements.

To regenerate the web assets from the native project after building Windows, run the following in PowerShell in `Kowloon-City` with FFmpeg on PATH. The extraction uses a large local intermediate mesh. Allow at least 2 GB of free disk space.

```powershell
python -m pip install numpy scipy pillow
rustup target add wasm32-unknown-unknown
New-Item -ItemType Directory -Force build/webraw,web/dist
$godot = "../Engine/Godot/.tools/Godot_v4.8-stable_win64_console.exe"
& $godot --headless --path Godot --script "$PWD/web/extract.gd"
& $godot --headless --path Godot --script "$PWD/web/props.gd"
python web/pack.py
python web/assets.py
rustc --edition=2021 --crate-type cdylib --target wasm32-unknown-unknown -C opt-level=s -C strip=symbols web/walk.rs -o web/dist/walk.wasm
node web/build.cjs
```

## Rendering and streaming

1. The C++ city generator and Godot scene produce mesh arrays, windows, laundry, leaves, lamps and collision shapes. The Python packer quantizes positions within each cell, stores signed normals, half-float UVs and per-vertex accessibility, then compresses byte planes with gzip.
2. A permanent shell provides terrain, foliage, architecture and window apertures. A separate height field and collision grid drive the Rust walking integrator at 120 Hz. A worker fetches nearby detail cells. Frustum tests, conservative occlusion, cancellation and a byte-budgeted LRU bound their cost.
3. Three.js presents custom GLSL shaders through WebGL 2. WebGPU, when available, computes the irradiance volume once. CPU baking is the fallback and can be tested with `?cpu`. A restored WebGL context reloads the scene. No cross-origin isolation or external asset host is required.
4. The lighting model combines local light lists, a sampled sky, near and district shadow maps, roughness, normal maps, glass with baked apartment and shop interiors, contact darkening and planar reflections. The render graph resolves the HDR scene, downsamples highlights and applies ambient occlusion, grading and edge filtering. Motion blur and depth of field are optional. Windows path tracing and DLSS are specific to the native RTX runtime.

| Desktop tier | Pixel cap | Shadow map | Reflection width | AO taps | Bloom levels | Detail budget |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| ULTRA | 8.29 MP | 3072 | 1920 | 22 | 5 | 192 MiB |
| HIGH | 2.1 MP | 2048 | 1104 | 13 | 3 | 96 MiB |
| MEDIUM | 1.44 MP | 1024 | 640 | 6 | 1 | 48 MiB |
| PERF | 0.81 MP | disabled | disabled | 0 | 0 | 24 MiB |

AUTO measures a small offscreen draw and adjusts resolution, update rates, effects and detail distance under sustained pressure. Mobile devices use smaller texture arrays, lower caps and fewer full-screen passes. F4 displays measured frame rate, GPU timer samples when available, and the estimated size of resident detail geometry. The last value excludes the base scene, textures, targets and driver memory.

## Verification

On a Windows Chrome instance with hardware acceleration, the first market build at 1280 × 720 and ULTRA showed 60 FPS, 3.6 ms sampled GPU time and 82 MiB of detail geometry. With permanent terrain and foliage, revised haze, darker recesses and rain ripples, the same camera showed 60 FPS, 4.0 ms sampled GPU time and 74 MiB of detail geometry. These are snapshots from separate runs on one machine. The later 1920 × 1080 capture included the market, a moving 13-shot tour, apartments and aerial views. The public screenshots and 20-second clip were taken from that web build.

**TODO / Capability Check** — Verify sustained play and memory pressure on physical iOS and Android devices, Safari, Edge, integrated GPUs and at 4K. GL recovery resets the walk. Native RTX and browser lighting can differ significantly.

See [material credits](../Materials.txt), [individual model credits](../props.md) and [Three.js license](../../docs/Three-LICENSE.txt).

