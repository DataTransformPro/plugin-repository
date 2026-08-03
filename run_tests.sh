#!/bin/zsh
set -e

cmake --build cmake-build-debug --target kernel_density_plugin_test
cmake-build-debug/test/kernel_density_plugin_test