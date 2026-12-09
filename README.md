# Side Driver

2d, side on, driving game. Inspired by Hill Climb Racing but pixelated.

Input and Rendering is done with Raylib. Physics are Box2D. EnTT is used for some stuff. FastNoiseLite is used for terrain generation.

EnTT, ImGui, and cereal are resolved through [Conan](https://conan.io/); raylib is fetched directly by CMake. FastNoiseLite's header is copied in direcly.

## Requirements
- CMake ≥ 3.28
- A C++23 compiler
- Conan 2
