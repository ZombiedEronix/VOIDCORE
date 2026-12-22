# VOIDCORE


AT THE MOMENT, THE ENGINE WILL NOT FUNCTION FULLY


[![Build (Linux)](https://github.com/ZombiedEronix/VOIDCORE/actions/workflows/build-linux.yml/badge.svg)](https://github.com/ZombiedEronix/VOIDCORE/actions)
[![Build (Windows)](https://github.com/ZombiedEronix/VOIDCORE/actions/workflows/build-windows.yml/badge.svg)](https://github.com/ZombiedEronix/VOIDCORE/actions)

A 3D game engine written in C++ 20


# Requirements (Windows):

- Visual Studio 2022 / 2026 (with «Desktop development with C++»)
- CMake (3.20 +) 
- Git
- Vulkan SDK (for shaderc compiler)


# Requirements (Linux):

- CMake (3.20 +) 
- Git
- pkg-config
- libshaderc
- mesa

## Make (Linux):

### Ubuntu

```sh
sudo apt install build-essential cmake pkg-config libshaderc-dev libgl1-mesa-dev
sudo apt install libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev
sudo apt install libxi-dev libxss-dev libwayland-dev libxkbcommon-dev
#===================================================================================

git clone --recursive https://github.com/ZombiedEronix/VOIDCORE
cd VOIDCORE
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j\$(nproc)
```

### ArchLinux

```sh
sudo pacman -S base-devel cmake pkgconf shaderc mesa libx11 libxext
sudo pacman -S libxrandr libxcursor libxfixes libxi libxss wayland libxkbcommon
#===================================================================================

git clone --recursive https://github.com/ZombiedEronix/VOIDCORE
cd VOIDCORE
cmake -B build -DCMAKE_BUILD_TYPE=Release

cmake --build build -j\$(nproc)
```

## Make (Windows):

Run in powershell:

```powershell
git clone --recursive https://github.com/ZombiedEronix/VOIDCORE
cd VOIDCORE
cmake -B build
cmake --build build --config Release -j4
```