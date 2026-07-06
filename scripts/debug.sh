#!/usr/bin/env bash

meson setup --debug build_debug
meson compile -C build_debug
mkdir bin
mv build_debug/game bin/