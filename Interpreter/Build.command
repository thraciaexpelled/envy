#!/usr/bin/env bash

set -xe

cmake -B ../build-envyc -S . -G "Unix Makefiles"
cmake --build ../build-envyc -j $(nproc)
