# Kowloon Walled City

Walk from the rain-soaked South Gate market to the rooftops in this first-person exploration game set in Hong Kong’s Kowloon Walled City.

**[Download for Windows x64](https://github.com/t9t9/Kowloon-City/releases/latest/download/Kowloon-City-Win64.zip)** · [Watch 20 seconds of gameplay](https://github.com/t9t9/Kowloon-City/releases/latest/download/Kowloon-Gameplay.mp4) · [Releases](https://github.com/t9t9/Kowloon-City/releases)

<p align="center">
  <img src="media/walk.gif" width="800" height="450" alt="A walk through the neon-lit alleys of Kowloon Walled City in the rain">
</p>

## Before the rain lets up

The pharmacy lights come on. Neon spills across the wet pavement. Follow the stalls from the South Gate into the courtyard. When you hear the engines, look up to catch a plane crossing the narrow strip of sky. Take the stairs on the right and cross a covered bridge to the apartments, or keep climbing until you reach the laundry lines on the roof.

The buildings draw on photographs of Kowloon Walled City. The layout and walking routes have been adapted for exploration.

## Twelve views

| South Gate market | Apartments at dusk |
| --- | --- |
| ![Shops along the South Gate market](media/01.jpg) | ![Apartment façade at dusk](media/02.jpg) |
| **Food stall** | **Courtyard** |
| ![A food stall in the alley](media/03.jpg) | ![Looking up from the courtyard](media/04.jpg) |
| **Flyover** | **Laundry lines** |
| ![A plane passing overhead](media/05.jpg) | ![Laundry hanging from a balcony](media/06.jpg) |
| **Covered bridge** | **Interior** |
| ![The covered passage between buildings](media/07.jpg) | ![A table beside a tiled wall](media/08.jpg) |
| **Rooftop** | **Apartments** |
| ![Water tanks and rooftop structures](media/09.jpg) | ![The apartment blocks in daylight](media/10.jpg) |
| **South Park** | **Aerial view** |
| ![The Walled City seen from the park](media/11.jpg) | ![The Walled City and the surrounding district from above](media/12.jpg) |

## Getting started

Extract the entire Windows archive. Keep the EXE, PCK and DLL files together. Launch **Kowloon-City.exe** on a Vulkan-capable PC or **Kowloon-RTX.exe** on compatible NVIDIA RTX hardware. Allow time for shaders to compile on first launch.

The game menus are in Korean. Press **Enter** on the first title option to start exploring, or press **F10** for a guided tour.

| Input | Action |
| --- | --- |
| WASD / Mouse | Move / Look around |
| Shift / Ctrl / Space | Run / Walk slowly / Jump |
| Esc or Tab | Open the map and choose a location |
| F / M | Toggle the flashlight / Toggle music |
| V / B / C | Switch to aerial view / Browse district views / Browse architectural views |
| Mouse wheel / Left drag / Right drag | Zoom / Pan / Orbit outside first-person mode |
| F10 | Start or stop the 13-shot tour |

## Development notes

The project uses Godot 4.8, C++ for the city and terrain, and Rust for movement. Parallax gives rooms depth as you walk past rain-streaked windows. Physically based materials distinguish painted metal from worn plaster. Laundry moves in the breeze, and the sound of rain softens under awnings.

The park loop now matches the adjacent footpath. The ground beneath the loop was reshaped to keep grass from breaking through the pavement. The optional RTX build supports path tracing, ray-traced ambient occlusion and DLSS on compatible hardware.

This repository contains the project overview and gallery. The Windows release includes the game and third-party notices.
