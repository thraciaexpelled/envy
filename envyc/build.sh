#!/usr/bin/env bash

set -xe

cmake -B /tmp/envyc/cmake/ -S . -G "Unix Makefiles"
cmake --build /tmp/envyc/cmake/ -j $(nproc)