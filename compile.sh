#!/bin/bash

# Checks if the directory exist.
if [ -d "build" ]; then
    rm -r build
    mkdir build
else
    mkdir build
fi

# Changes directory and builds the project.
cd build
cmake ..
make -j$(nproc)


