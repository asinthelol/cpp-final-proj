#!/bin/bash

# Build script for compiling C++ to WebAssembly using Emscripten
# Make sure you have Emscripten installed: https://emscripten.org/docs/getting_started/downloads.html

# Check if emcc is available
if ! command -v emcc &> /dev/null; then
    echo "ERROR: Emscripten not found in PATH!"
    echo ""
    echo "Please install Emscripten and activate it:"
    echo "  1. Run: npm run setup:emscripten"
    echo "  2. Activate environment: source ./emsdk/emsdk_env.sh"
    echo ""
    echo "Or add emsdk to your PATH permanently."
    exit 1
fi

# Output directory
OUTPUT_DIR="./public/wasm"
mkdir -p $OUTPUT_DIR

echo "Compiling fluid simulation to WebAssembly..."
echo ""

# Compile C++ to WebAssembly
emcc src/cpp/fluid_physics.cpp \
  -o $OUTPUT_DIR/fluid_physics.js \
  -O3 \
  -s WASM=1 \
  -s MODULARIZE=1 \
  -s EXPORT_NAME="createFluidModule" \
  -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap","getValue","setValue"]' \
  -s ALLOW_MEMORY_GROWTH=1 \
  -s EXPORTED_FUNCTIONS='["_malloc","_free"]' \
  -s INITIAL_MEMORY=16777216 \
  --bind

if [ $? -eq 0 ]; then
    echo ""
    echo "========================================"
    echo "Build complete! Files generated:"
    echo "  - $OUTPUT_DIR/fluid_physics.js"
    echo "  - $OUTPUT_DIR/fluid_physics.wasm"
    echo "========================================"
    echo ""
    echo "You can now run: npm run dev"
    echo ""
else
    echo ""
    echo "========================================"
    echo "Build failed! Error code: $?"
    echo "========================================"
    echo ""
    exit 1
fi
