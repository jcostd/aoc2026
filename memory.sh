#!/bin/sh

F=$1
if [ -f "$F" ]; then
    valgrind --leak-check=full \
            --show-leak-kinds=all \
            --track-origins=yes \
	    "$F" "$@"

else
    echo "usage: memory.sh executableXX [extra valgrind params]"
fi
