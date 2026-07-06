#!/usr/bin/env bash

meson setup --debug build_web --cross-file=wasm.ini
meson compile -C build_web 
mkdir bin
mv build_web/game.html bin/
mv build_web/game.js bin/
mv build_web/game.data bin/
mv build_web/game.wasm bin/