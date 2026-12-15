#!/bin/bash

set -e

cd $(dirname -- ${BASH_SOURCE[0]})

day=$1

if [[ $# -ne 1 ]]; then
	printf "Invalid number of arguments. Expected: build <day directory>"
	exit 1
fi

if [[ ! -d $day ]]; then
	printf "\"%s\" is not a valid directory" $day
	exit 1
fi

cd $day

mkdir -p build
cd build

WARN_OPTS=(-Wall -Wextra -Wshadow -Wno-unused-parameter -Wno-bitwise-instead-of-logical)
DEBUG_OPTS=(-O0 -ggdb)

clang ${WARN_OPTS[@]} ${DEBUG_OPTS[@]} -I../.. -lm -o day$day ../main.c
