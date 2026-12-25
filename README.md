# Disabled-AI-Movement-Fix

An SKSE plugin that fixes a bug where NPCs could still move when AI is disabled.

## Requirements

- [Git](https://git-scm.com)
  - Add to your `PATH`
- [Visual Studio Community 2026](https://visualstudio.microsoft.com)
  - Desktop development with C++

## User Requirements

- [Address Library for SKSE](https://www.nexusmods.com/skyrimspecialedition/mods/32444)
  - Needed for SSE
- [VR Address Library for SKSEVR](https://www.nexusmods.com/skyrimspecialedition/mods/58101)
  - Needed for VR

## Register Visual Studio as a Generator

- Open `x64 Native Tools Command Prompt`
- Run `cmake`
- Close the cmd window

## Building

```
git clone https://github.com/VanCZ1/Disabled-AI-Movement-Fix.git
cd Disabled-AI-Movement-Fix
git submodule update --init --recursive
```

```
cmake --preset release
cmake --build --preset release
```
