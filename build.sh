#!/bin/sh

# bootstrap environment
BIN="./bin"
mkdir -p "$BIN"

F=$1
if [ -f "$F" ]; then
    NAME=$(basename "$F" .c)
    gcc -std=c99 -Wall -Wextra -ggdb $CFLAGS -lm -o "$BIN/$NAME" util.c "$F"
else
    echo "usage: build.sh dayXX.c"
    exit 1
fi
