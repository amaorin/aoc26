#!/bin/bash

set -e

cd $(dirname -- ${BASH_SOURCE[0]})

day=$1
input=$2

if [[ $# -ne 2 ]]; then
	printf "Invalid number of arguments. Expected: run <day directory> <input file relative to directory>"
	exit 1
fi

if [[ ! -d $day ]]; then
	printf "\"%s\" is not a valid directory" $day
	exit 1
fi

cd $day

if [[ ! -f $input ]]; then
	printf "input file \"%s\" does not exist" $input
	exit 1
fi

mkdir -p build
cd build

../../build.sh $1

cd ..
build/day$day $input
