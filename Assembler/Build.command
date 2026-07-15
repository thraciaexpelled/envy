#!/usr/bin/env bash

set -xe

cmake -B ../build-envy -S . -G "Unix Makefiles"
cmake --build ../build-envy -j $(nproc)
