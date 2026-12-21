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
node --test ../Engine/Render/web/engine.test.mjs ../Engine/Render/web/radiance.test.mjs
python -m http.server 8756 --bind 127.0.0.1 --directory web/dist
```

In another terminal in `Kowloon-City`, run `node web/test.cjs` for Chrome smoke tests or `node web/capture.cjs` for screenshots and a 1080p WebM capture. Both accept a server URL as the first argument. Set `KOWLOON_BROWSER=msedge` to run the smoke test in Edge. For fixed-camera 1080p measurements run `node web/look-test.cjs final http://127.0.0.1:8756/`. For the touch and CPU fallback checks run `node web/verify.cjs`. The clean build reuses packed game data from `docs`. Bundle files live in `web/dist`. Copy its **contents**, including .nojekyll, to the repository's `docs` to stage a Pages update. Exclude unused numbered cell files if the world layout changes.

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
python web/surfaces.py
python web/probes.py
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

**ULTRA is selected on every new load.** It stays fixed even if the offscreen draw estimates a lower tier. Choose **AUTO** under Esc to use that estimate and adjust resolution, update rates, effects and detail distance under sustained pressure. Mobile devices use smaller texture arrays, lower caps and fewer full-screen passes. F4 displays measured frame rate, GPU timer samples when available, and the estimated size of resident detail geometry. The last value excludes the base scene, textures, targets and driver memory.

## ULTRA lighting pipeline

1. `probes.py` voxelizes the permanent city shell into a 256 × 80 × 144 grid with 0.5 m cells. The compressed 298,066-byte field distinguishes walls, windows, lanterns and luminous signs. It does not depend on the player's current streamed detail cells.
2. At load time, [radiance.wgsl](../../Engine/Render/web/radiance.wgsl) first shades occupied cells from nearby lamps with visibility tests. A second dispatch traces 40 directions per desktop probe or 12 on mobile to estimate bounced light and sky exposure. [radiance.mjs](../../Engine/Render/web/radiance.mjs) transfers the result to a WebGL 2 volume once. Without a suitable GPU it uses a separable CPU approximation. The F4 overlay identifies the active path.
3. [surfaces.js](surfaces.js) decodes four 2K color and four normal/roughness maps from the native scans in a worker. They add 12.3 MiB of network data and about 171 MiB of GPU texture storage with mipmaps. Decoding starts after the base assets, on desktop ULTRA with worker and OffscreenCanvas support and at least 8 GiB if a device memory hint is available. Mobile, software rendering and lower quality modes retain smaller textures. Switching to a lower tier frees the extra set.
4. [city.frag](city.frag) combines parallax shop and apartment probes, triplanar metal finishes, damp plaster, GGX lighting, rippled planar reflections, local voxel rays and two shadow cascades. The main pass stores view-space normals, roughness and reflectance alongside color on desktop HIGH and ULTRA. [reflections.frag](reflections.frag) uses this data for contact occlusion, diffuse color transfer and screen-space reflections. ULTRA also tests short rays towards nearby light sources.
5. [mist.frag](mist.frag) integrates scattered light up to the depth buffer. ULTRA takes up to 42 steps at half width and height. HIGH takes 24 at one third. The final pass composites this light with the scene, bloom, tone mapping and edge filtering. Camera blur and depth of field remain optional.
6. These are bounded approximations. The voxel field does not include moving actors. Screen-space reflections fade toward the edges. Off-screen light falls back to the field and sky. Native hardware path tracing and DLSS remain specific to the Windows RTX edition.

## Verification

Windows with an RTX 5090, accelerated Chrome, 1920 × 1080. The previous default was AUTO and selected ULTRA on this machine. The new build opened in fixed ULTRA. Both runs used the same camera route. Each window covered about 2.05 seconds. GPU values are filtered timer readings at the end of each window, separate from the measured time between animation frames.

| Camera | Previous GPU | New GPU | New mean interval | New p95 interval |
| --- | ---: | ---: | ---: | ---: |
| South Gate, fixed | 3.6 ms | 4.2 ms | 16.67 ms | 16.8 ms |
| Market walk | 3.8 ms | 3.9 ms | 16.67 ms | 16.8 ms |
| F10, moving camera | 3.9 ms | 4.1 ms | 16.67 ms | 16.8 ms |

In the comparison run the local title became interactive after 3.89 s, previously 2.22 s. This includes shader setup and local loading. The additional 2K scans load in the background. The gallery and 20-second recording were captured in Chrome using this build. Chrome at 3840 × 2160 and Edge at 1920 × 1080 also displayed 60 FPS during short market and tour checks on this computer. Resizing and simulated WebGL loss and recovery were checked in both browsers. Recovery resets the walk. Android touch emulation with WebGPU disabled covered the title, menu, stairs and rooftop.

**TODO / Capability Check** — Verify physical iOS and Android devices, Safari, integrated GPUs and sustained memory pressure at 4K. Network speed, hardware and shader caches can all change load times and performance.

See [material credits](../Materials.txt), [individual model credits](../props.md) and [Three.js license](../../docs/Three-LICENSE.txt).
