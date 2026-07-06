#!/usr/bin/env bash

meson setup build_release
meson compile -C build_release
mkdir bin
mv build_release/game bin/