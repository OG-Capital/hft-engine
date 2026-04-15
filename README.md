# hft-engine

[![CI](https://github.com/OG-Capital/hft-engine/actions/workflows/ci.yml/badge.svg)](https://github.com/OG-Capital/hft-engine/actions/workflows/ci.yml)

Low-latency trading engine in C++.

Internal component. Development happens in private forks; this repository tracks shared interfaces and reference implementations.

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/hft_engine
```

Requires C++20 compiler and CMake 3.20+.
