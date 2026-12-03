#!/bin/sh

F=$1
if [ -f "$F" ]; then
    shift
    valgrind --leak-check=full \
            --show-leak-kinds=all \
            --track-origins=yes \
	    "$F" "$@"

else
    echo "usage: memory.sh executable [program args]" >&2
    exit 1
fi
