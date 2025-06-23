#!/bin/bash
mkdir -p build
cmake -S . -B build/ -Wno-dev # -DCMAKE_BUILD_TYPE=Debug
cd build
make -j4
cmake --install . --prefix ../
cd -