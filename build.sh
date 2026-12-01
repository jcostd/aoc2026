#!/bin/sh

# bootstrap environment
BIN="./bin"
if [ ! -d "$BIN" ]; then
    mkdir "$BIN"
fi

F=$1
if [ -f "$F" ]; then
    NAME=$(basename "$F")
    echo "$NAME"
    gcc -Wextra -Wall -ggdb -o"$BIN/$NAME" util.c "$F"
else
    echo "usage: build.sh dayXX.c"
fi
