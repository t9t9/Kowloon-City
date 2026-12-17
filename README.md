# 구룡성채 · Kowloon Walled City

비 내리는 남문 시장에서 옥상까지, 홍콩 구룡성채를 배경으로 한 1인칭 탐방 게임입니다.  
Walk from the rain-soaked South Gate market to the rooftops in this first-person interpretation of Kowloon Walled City.

**[Windows x64 다운로드 · Download](https://github.com/t9t9/Kowloon-City/releases/latest/download/Kowloon-City-Win64.zip)**　·　[20초 플레이 영상 · Gameplay](https://github.com/t9t9/Kowloon-City/releases/latest/download/Kowloon-Gameplay.mp4)　·　[Releases](https://github.com/t9t9/Kowloon-City/releases)

![남문에서 시작하는 산책 · A walk from the South Gate](media/walk.gif)

## 비가 그치기 전에

약방 불이 켜지고, 젖은 골목 위로 네온이 번집니다. 남문에서 출발해 가게 사이를 지나면 중정이 나옵니다. 비행기 소리가 들리면 잠시 위를 올려다보세요. 아파트 사이로 난 작은 하늘을 여객기가 가로지릅니다. 오른쪽 계단으로 올라가 구름다리를 건너면 주택 복도가, 더 올라가면 빨래가 흔들리는 옥상이 기다립니다.

사진 자료에서 출발해 탐방할 수 있도록 공간과 동선을 재구성했습니다. 실제 구룡성채와 건물 배치가 다를 수 있습니다.

## Before the rain lets up

The pharmacy lights come on. Neon spills across the wet pavement. Follow the stalls from the South Gate into the courtyard. When you hear the engines, look up to catch a plane crossing the narrow strip of sky. Take the stairs on the right and cross a covered bridge to the apartments, or keep climbing until you reach the laundry lines on the roof.

The architecture draws on photographs. The layout and routes have been adapted for exploration.

## 산책의 열두 장면 · Twelve views

| 남문 시장 · South Gate market | 저녁 외벽 · Dusk façade |
| --- | --- |
| ![Market](media/01.jpg) | ![Façade](media/02.jpg) |
| **골목 식당 · Food stall** | **중정 · Courtyard** |
| ![Stall](media/03.jpg) | ![Courtyard](media/04.jpg) |
| **머리 위 여객기 · Flyover** | **발코니 · Laundry lines** |
| ![Aircraft](media/05.jpg) | ![Laundry](media/06.jpg) |
| **구름다리 · Covered bridge** | **실내 · Interior** |
| ![Bridge](media/07.jpg) | ![Interior](media/08.jpg) |
| **옥상 · Rooftop** | **주거동 · Apartments** |
| ![Roof](media/09.jpg) | ![Apartments](media/10.jpg) |
| **남쪽 공원 · South park** | **성채 전경 · Aerial view** |
| ![Park](media/11.jpg) | ![District](media/12.jpg) |

## 실행 · Getting started

Windows용 ZIP을 모두 풀고 같은 폴더의 EXE, PCK, DLL 파일을 함께 유지하세요. Vulkan 지원 PC는 **Kowloon-City.exe**, 호환 NVIDIA RTX 환경은 **Kowloon-RTX.exe**를 실행하세요. 첫 실행 시 셰이더 준비에 시간이 걸릴 수 있습니다.

Extract the entire Windows archive. Keep all EXE, PCK and DLL files together. Start **Kowloon-City.exe** on a Vulkan-capable PC or **Kowloon-RTX.exe** on compatible NVIDIA RTX hardware. Allow time for shaders to compile on first launch.

| 입력 · Input | 동작 · Action |
| --- | --- |
| WASD · Mouse | 걷기와 시선 이동 · Walk and look |
| Shift · Ctrl · Space | 달리기, 천천히 걷기, 점프 · Run, slow walk, jump |
| Esc / Tab | 지도와 장소 이동 · Map and locations |
| F · M | 손전등, 음악 · Flashlight, music |
| V · B · C | 항공, 주변 경관, 건축 시점 · Aerial, landscape and architecture views |
| Wheel · Left drag · Right drag | 감상 시점에서 확대, 이동, 회전 · Zoom, pan and orbit in viewing modes |
| F10 | 13개 장면의 자동 시연 시작과 종료 · Toggle the 13-shot tour |

## 개발 기록 · Development notes

Godot 4.8에서 C++로 건물과 지형을 생성하고 Rust로 보행을 처리했습니다. 창문을 지날 때는 시점에 따라 달라지는 실내 깊이와 유리 표면의 빗물 자국을 함께 볼 수 있습니다. 금속과 회벽의 질감, 바람에 움직이는 천, 차양 아래에서 잦아드는 빗소리를 다듬었습니다. 남쪽 공원은 순환로와 산책로의 포장 색을 맞추고 길 위로 솟던 지형을 정리했습니다.

The project uses Godot 4.8, C++ for the city and terrain, and Rust for movement. Parallax interiors sit behind rain-streaked glass. PBR materials distinguish painted metal from worn plaster. Laundry moves in the breeze, and the rain softens under awnings. The park loop now matches the adjacent footpath, with the terrain graded beneath both edges. The optional RTX build supports path tracing, ray-traced ambient occlusion and DLSS on compatible hardware.

이 저장소에는 소개 자료만 있으며 실행 파일과 제3자 고지는 릴리스 ZIP에 있습니다.  
This repository contains presentation media only. The Windows release includes the game and third-party notices.
