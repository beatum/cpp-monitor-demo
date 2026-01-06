# cpp-monitor-demo

A small C++ demo of the **Monitor** pattern using `std::mutex` + `std::condition_variable`.

## What you get

- `BoundedBufferMonitor<T>`: A classic bounded-buffer monitor.
- `monitor_demo`: A producer/consumer demo.

## Requirements

- CMake >= 3.20
- A C++17 compiler

## Build (CLI)

```bash
cmake -S . -B build
cmake --build build -j
./build/monitor_demo
```

## Build (using CMake Presets)

This repo includes `CMakePresets.json`.

```bash
cmake --preset default
cmake --build --preset default
./build/default/monitor_demo
```

## VS Code (CMake Tools)

1. Install extensions: **CMake Tools** and a C++ toolchain.
2. Open the folder.
3. Select the preset `default` (or configure kits/toolchain).
4. Build and run `monitor_demo`.

## Project layout

```
cpp-monitor-demo/
  CMakeLists.txt
  CMakePresets.json
  include/
    BoundedBufferMonitor.hpp
  src/
    main.cpp
  .vscode/
    settings.json
  .gitignore
```

## Notes

- `condition_variable::wait(lock, predicate)` is used to handle spurious wakeups safely.
- All shared state is private and only accessed under a single mutex (monitor-style).
