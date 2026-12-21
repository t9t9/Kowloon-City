# Kowloon Walled City

**[Play in your browser · 브라우저에서 바로 플레이](https://t9t9.github.io/Kowloon-City/)**

Walk from the rain-soaked South Gate market to the rooftops of Kowloon Walled City in Hong Kong. Choose **탐험 시작** to walk or **건축 시연** to watch the guided tour. A hardware-accelerated WebGL 2 browser is required. Graphics start at **ULTRA**. For slower devices, open **Esc** and select **AUTO** to let the game adapt as you explore.

[Watch 20 seconds of browser gameplay](media/web/Kowloon-Web.mp4) · [Download for Windows x64](https://github.com/t9t9/Kowloon-City/releases/download/v1.0.0/Kowloon-City-Win64.zip) · [Build from source](Kowloon-City/web/README.md)

<p align="center">
  <img src="media/web/walk.gif" width="800" height="450" alt="A night bus, shopfronts reflecting on wet paving and a close view of laundry on the balconies">
</p>

## Before the rain lets up

The pharmacy lights come on. Neon spills across the wet pavement. Follow the stalls from the South Gate into the courtyard. When you hear the engines, look up to catch a plane crossing the narrow strip of sky. Take the stairs on the right and cross a covered bridge to the apartments, or keep climbing until you reach the laundry lines on the roof.

The buildings draw on photographs of Kowloon Walled City. The layout and walking routes have been adapted for exploration.

## Twelve views from the web game

| South Gate market | Minibus at the entrance |
| --- | --- |
| ![Market at street level](media/web/01.jpg) | ![Minibus and illuminated apartments](media/web/02.jpg) |
| **Neon alley** | **Laundry lines** |
| ![Reflections in the wet alley](media/web/03.jpg) | ![Clothing on the balconies](media/web/04.jpg) |
| **Inner courtyard** | **Covered bridge** |
| ![Looking up from the courtyard](media/web/05.jpg) | ![An elevated passage](media/web/06.jpg) |
| **West apartment** | **Southeast corner** |
| ![Table in a tiled room](media/web/07.jpg) | ![Dense tenement façades](media/web/08.jpg) |
| **East light well** | **Rooftop** |
| ![Enclosed balconies at night](media/web/09.jpg) | ![Water tank and antennas](media/web/10.jpg) |
| **City and park** | **Evening from the west** |
| ![District from above](media/web/11.jpg) | ![Lights across the open lot](media/web/12.jpg) |

## Controls

The game menus are in Korean. On a touchscreen, use the stick on the left, drag on the right to look around and tap the menu for locations and settings.

| Web input | Action |
| --- | --- |
| Enter / F10 | Start walking / Toggle the 13-shot tour |
| WASD / Mouse | Move / Look around, or drag to look when the pointer is free |
| Shift / Ctrl / Space | Run / Walk slowly / Jump |
| Esc | Open the location menu and graphics settings |
| F / M | Toggle flashlight / Music |
| R / T | Toggle rain / Daylight |
| V / B / C | Aerial view / District views / Architectural views |
| Wheel / Left drag / Right drag | Zoom / Pan / Orbit in inspection views |
| F4 / Home | Performance display / Return to title |

## Development notes

The Godot 4.8 project uses C++ to build the city and Rust to drive walking. The web version streams the same architecture into Three.js and runs the movement code in WebAssembly. Look through shop windows as you walk past, watch laundry stir, or stop to see the signs ripple in the rain. Roughness and normal maps distinguish oxidized metal, plaster, wood and wet stone.

The new WebGL 2 renderer uses layered reflections, contact shadows and light scattering through rain. On supported devices, WebGPU runs two WGSL passes to trace how light from signs and windows reaches the walls around them. Desktop ULTRA also streams 2K plaster, asphalt and oxidized metal textures. Press **F4** to see which lighting path your browser is using.

For Windows, extract the entire archive and keep the EXE, PCK and DLL files together. Launch **Kowloon-City.exe** on a Vulkan-capable PC or **Kowloon-RTX.exe** on compatible NVIDIA RTX hardware. Path tracing, ray-traced ambient occlusion and DLSS are available in the native RTX version. [Windows gallery](media/) · [Releases](https://github.com/t9t9/Kowloon-City/releases)

<details>
<summary>한국어 · 이야기와 개발 기록</summary>

### 비가 그치기 전에

남문 약방에 불이 켜지면 젖은 골목 위로 간판의 빨간 빛이 번집니다. 노점 사이를 지나 중정에 들어서면 머리 위로 비행기 소리가 들립니다. 좁은 하늘을 가로지르는 비행기를 따라 시선을 올려 보세요. 오른쪽 계단을 올라 공중 복도를 건너면 작은 집이 나오고, 더 올라가면 빨래가 흔들리는 옥상에 닿습니다.

구룡성채 사진을 바탕으로 건물을 만들고 산책할 수 있도록 공간과 동선을 재구성했습니다. Godot와 C++로 만든 건물과 지형을 구역별로 나누어 웹에서 불러오고, Rust로 작성한 이동 코드를 WebAssembly로 실행합니다. 창문 안쪽에는 시선에 따라 달라지는 실내 풍경을 넣고, 젖은 바닥에는 네온과 빗방울이 비치도록 했습니다.

**탐험 시작**을 누르면 직접 걸을 수 있습니다. **F10**으로 13개 장면의 건축 시연을 보고 **Esc**로 장소와 그래픽 품질을 고를 수 있습니다. 화질은 **ULTRA**로 시작합니다. 기기 성능에 따라 화질을 조절하려면 **AUTO**를 선택하세요.

WebGL 2에서 간판과 상가가 유리와 물웅덩이에 비치고 빗속으로 조명이 퍼지도록 바꿨습니다. WebGPU 지원 기기에서는 WGSL로 건물과 창문 사이에 빛이 어떻게 반사되는지 계산합니다. PC의 ULTRA 모드에서는 벽과 산화 금속, 아스팔트의 2K 재질도 추가로 불러옵니다. **F4**로 사용 중인 조명 방식과 성능을 확인할 수 있습니다.

</details>

[Material credits](Kowloon-City/Materials.txt) · [Model credits](Kowloon-City/props.md) · [Three.js license](docs/Three-LICENSE.txt)
