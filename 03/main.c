#include "common.h"

int
main(int argc, char** argv)
{
	String input = LoadInput(argc, argv);

	umm width = 0;
	for (umm i = 0; i < input.len && input.data[i] != '\n'; ++i) ++width;

	umm height = input.len / width;
	(void)height;

	umm part1_result = 1;
	umm part2_result = 0;
	printf("Part 1: %lu\n", part1_result);
	printf("Part 2: %lu\n", part2_result);

	return 0;
}
