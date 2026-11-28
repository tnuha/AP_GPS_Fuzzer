#!/bin/env bash

export CC=afl-clang-fast
export CXX=afl-clang-fast++

if [ ! -d ./ardupilot ]; then
  git clone --recurse-submodules \
    --branch Plane-4.7.3 \
    git@github.com:ArduPilot/ardupilot.git

  cd ardupilot
  git apply ../ardupilot.patch
  if [[ $? != 0 ]]; then
    echo "patch failed, revisit"
    exit -1
  fi

  ./waf configure --board sitl
  ./waf copter

  cd -
fi

afl-clang-fast++ \
  -fsanitize=fuzzer \
  -Wl,--wrap=malloc \
  -I ./ardupilot/libraries -I ./ardupilot/build/sitl \
  -I ./ardupilot/build/sitl/libraries/GCS_MAVLink/ \
  ./ardupilot/build/sitl/**/*.o \
  ./ardupilot/build/sitl/**/*.a \
  ./harness.cpp -o harness

