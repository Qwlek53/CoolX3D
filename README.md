# CoolX3D

CoolX3D is a small raycasting 3D maze renderer written in C++20 with SFML 3. It uses a CPU framebuffer, digital differential analysis (DDA), and PNG texture sheets to display a textured first-person environment.

![Screenshot of CoolX3D](assets/extra/demo.png)

## Features

- First-person raycasting renderer
- Textured walls and floors
- 32 x 32 tile-based map
- Fisheye correction
- Collision detection against map walls
- Breakable secret-room walls
- 320 x 240 internal framebuffer scaled to a 640 x 480 SFML window
- 60 FPS frame limit

## Controls

| Key | Action |
| --- | --- |
| W | Move forward |
| S | Move backward |
| A | Strafe left |
| D | Strafe right |
| Left Arrow | Turn left |
| Right Arrow | Turn right |
| Left Ctrl | Break a nearby secret wall |
| Window close button | Exit |

## Requirements

- A C++20-compatible compiler
- CMake 3.28 or newer
- SFML 3 with the Graphics component

On Debian/Ubuntu-based systems, SFML may be installed with:

```bash
sudo apt install libsfml-dev
```

Package names and availability vary by distribution.

## Build

From the project root:

```bash
cmake -S . -B cmake-build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug
```

For a release build:

```bash
cmake -S . -B cmake-build-release -DCMAKE_BUILD_TYPE=Release
cmake --build cmake-build-release
```

## Run

Run the executable from the build directory or project root. CMake configures the game to load textures from this project's `assets/tex` directory, regardless of the current working directory:

```bash
cd cmake-build-debug
./CoolX3D
```

For a release build:

```bash
cd cmake-build-release
./CoolX3D
```

## Project Structure

```text
CoolX3D/
├── assets/tex/       Wall and floor textures
├── CMakeLists.txt    CMake project and SFML configuration
├── src/
│   ├── Constants.h   Rendering, map, and texture dimensions
│   ├── GameMaps.h    32 x 32 map layout
│   ├── Map.{h,cpp}   Map storage and lookup
│   ├── Player.{h,cpp} Player position and direction
│   ├── Texture.{h,cpp} Texture-sheet tile extraction
│   ├── Color.{h,cpp} Color helpers
│   └── main.cpp      Rendering loop and input handling
└── LICENSE           MIT License
```

## Map and Textures

The map layout is stored in `src/GameMaps.h`. Its values correspond to wall types:

- `0`: Open floor
- `1`: Wall texture 1
- `2`: Wall texture 2
- `3`: Wall texture 3
- `4` and `5`: Breakable secret-room walls

Look directly at a breakable wall from close range and hold Left Ctrl to open it.

Wall tiles are read from `assets/tex/walls.png`, and floor/ceiling tiles are read from `assets/tex/floors.png`.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE).