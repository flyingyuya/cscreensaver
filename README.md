# <p align="center">cscreensaver</p>

https://github.com/user-attachments/assets/379de6e2-7f0d-4281-92ed-e843f2c64915

## About

A C course design assignment for school: design a simple screen saver. Currently only tested on ArchLinux, but there are still a lot of bugs on Wayland compositor.

## Plan

System Aspects:
- [x] Customized configuration
- [x] Dynamic module management
- [ ] More shortcuts
- [ ] Full support for Wayland compositor
- [ ] Others

Module Aspects:
- [x] Meteor shower
- [x] Matrix rain
- [ ] Audio visualization
- [ ] Custom images
- [ ] Others

## Framework

The overall structure of the project is as follows:
```text
cscreensaver/
    ├── protocols/                   # Wayland protocols file
    │       └── wlr-layer-shell-unstable-v1.xml
    ├── src/                         # Store all source code
    │    ├── modules/               # Stores all visualization modules
    │    │     ├── matrix.c        # Matrix rain module
    │    │     ├── matrix.h
    │    │     ├── meteor.c        # Meteor shower module
    │    │     └── meteor.h
    │    ├── toml/                      # toml17 parse library
    │    │     ├── LICENSE.txt
    │    │     ├── tomlc17.c
    │    │     └── tomlc17.h
    │    ├── config.c               # Configuration file reading
    │    ├── config.h
    │    ├── core.c                 # Core layer implementation
    │    ├── core.h
    │    ├── main.c                 # Program entry
    │    ├── module_manager.c       # Module management layer
    │    ├── module_manager.h
    │    ├── renderer.c             # Advanced rendering layer
    │    ├── renderer.h
    │    ├── wayland_integration.c  # Wayland support
    │    ├── wayland_integration.h
    │    ├── wayland_layer_shell.c
    │    └── wayland_layer_shell.h
    ├── CMakeLists.txt          # Cmake configuration
    ├── config.toml             # Configuration file (for testing)
    └── test.sh                 # Test script
```

## Installation

Compiling from source:
1. Install dependencies:
    - SDL3
    - SDL3_ttf
    - cmake
    - git

2. Clone this project:
```
git clone https://github.com/flyingyuya/cscreensaver.git
```

3. compiling：
```
mkdir build && cd build
cmake ..
make
```

## Usage

View help information:
```
./cscreensaver -h
```
or
```
./cscreensaver --help
```

Shortcuts:
- Toggle display module: `Tab`
- Exit cscreensaver program: `Esc`
