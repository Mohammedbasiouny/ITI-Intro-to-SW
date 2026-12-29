#!/usr/bin/env bash
set -e

EXTRA_FLAGS=""
case "$(uname -s)" in
    MINGW*|MSYS*)
        if [ -d "/c/msys64/ucrt64/bin" ]; then
            export PATH="/c/msys64/ucrt64/bin:$PATH"
        fi
        EXTRA_FLAGS="-static-libgcc -static-libstdc++"
        ;;
esac

g++ -std=c++14 -Wall -Wextra -Wpedantic -Isrc $EXTRA_FLAGS src/main.cpp src/models/*.cpp src/services/*.cpp src/storage/*.cpp src/ui/*.cpp -o atm
./atm
