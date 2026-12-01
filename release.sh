#!/usr/bin/env bash
# Author: Gino Francesco Bogo

clear

path=$(
    cd "$(dirname "$0")"
    pwd -P
)

echo "Path: $path"

# Clean phase (from clean.sh)
echo "Cleaning..."
rm -rf $path/build 2>/dev/null
echo "... all cleaned."

# Build phase (from build.sh)
echo "Building..."
mkdir $path/build 2>/dev/null
cd $path/build

# Always build in release mode
cmake $path -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=release

make -j$(nproc)

# Strip debug symbols from the release executable
strip $path/build/bin/gollama_manager 2>/dev/null || true

# Copy compile_commands.json to the root path
cp $path/build/compile_commands.json $path/

echo "... rebuild complete."
