#!/usr/bin/bash
if [[ $1 == "clean" ]] ; then
  echo "Clean build - Removing ./build/bin/"
  rm -rf ./build/bin/
fi

cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build


