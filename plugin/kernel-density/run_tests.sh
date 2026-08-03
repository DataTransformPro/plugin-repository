#!/bin/zsh
set -e

cmake --build build-debug --target kernel_density_plugin_test
build-debug/kernel_density_plugin_test