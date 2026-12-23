#!/usr/bin/env bash

ignore_warning_flags="-Wno-missing-field-initializers -Wno-override-init -Wno-override-init-side-effects"

common_flags_internal="-DAOC_SLOW=1 -DAOC_INTERNAL=1 -ffile-prefix-map=old=new -g -W -pipe" # -fsanitize=address"
common_flags_external="-DAOC_SLOW=0 -DAOC_INTERNAL=0 -ffile-prefix-map=old=new -g -W -pipe -O3"

pkgs=""
linker_flags="-lm -ldl -lpthread"

echo "Generating ctags..." 

ctags --recurse=yes \
    --exclude=.git \
    --exclude=build \
    --exclude=data \
    --exclude=.direnv \
    --c++-kinds=+p \
    . &

echo "Making build dir..." 

mkdir -p build

echo "Compiling..." 

export NIX_HARDENING_ENABLE=""
gcc -std=gnu11 \
    $common_flags_internal \
    $ignore_warning_flags \
    $(realpath src/linux_aoc.c) \
    -o build/aoc \
    $linker_flags -Wl,-rpath,$(realpath build)

echo "Done!"
