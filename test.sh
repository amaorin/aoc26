#!/bin/bash

set -e

cd $(dirname -- ${BASH_SOURCE[0]})

day=$1

if [[ $# -ne 1 ]]; then
	printf "Invalid number of arguments. Expected: test <day directory>"
	exit 1
fi

if [[ ! -d $day ]]; then
	printf "\"%s\" is not a valid directory" $day
	exit 1
fi

cd $day

	../build.sh $1

expect()
{
	test_file=$1
	expected_part1=$2
	expected_part2=$3

	result=(
		$(
			build/day$day $test_file      \
			| grep '[pP]art\s*[0-9]\s*:'  \
			| sort -n                     \
			| tr '\n' ':'                 \
			| awk -F':' '{ print $2 $4 }'
		)
	)

	part1=${result[0]}
	part2=${result[1]}

	failed=0
	failed_part=0
	failed_expected=0
	failed_got=0

	if [ "$expected_part1" -ne "-1" ]; then
		if [ "$part1" -ne "$expected_part1" ]; then
			failed=1
			failed_part=1
			failed_expected=$expected_part1
			failed_got=$part1
		fi
	fi

	if [ "$failed" -eq "0" ]; then
		if [ "$expected_part2" -ne "-1" ]; then
			if [ "$part2" -ne "$expected_part2" ]; then
				failed=1
				failed_part=2
				failed_expected=$expected_part2
				failed_got=$part2
			fi
		fi
	fi

	printf "%s" $test_file

	intended_line_len=30
	line_len=${#test_file}
	while (( line_len < intended_line_len)); do
		echo -n .
		line_len=$((line_len+1))
	done

	if [ "$failed" -eq "0" ]; then
		printf "\033[0;32mpassed\033[0;0m\n"
	else
		printf "\033[0;31mfailed\033[0;0m\n"

		if [ "$failed" -ne "0" ]; then
			echo Part $failed_part does not match
			echo expected $failed_expected got $failed_got
			echo test input:
			cat $test_file

			exit 1
		fi
	fi
}

source ./test.sh
