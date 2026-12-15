#include "common.h"

int
main(int argc, char** argv)
{
	String input = LoadInput(argc, argv);

	umm width = 0;
	for (umm i = 0; i < input.len && input.data[i] != '\n'; ++i) ++width;

	umm stride = width + 1;
	umm height = input.len / stride;

	umm square_count = 0;
	for (umm y = 0; y < height; ++y)
	{
		for (umm x = 0; x < width; ++x)
		{
			if (input.data[y*stride + x] != '#') continue;

			umm limit_x = width  - x;
			umm limit_y = height - y;

			umm limit = limit_x;
			if (limit_y < limit) limit = limit_y;

			for (umm s = 1; s < limit; ++s)
			{
				u8 corner_01 = (input.data[(y+s)*stride +     x] == '#' ? 1 : 0);
				u8 corner_10 = (input.data[    y*stride + (x+s)] == '#' ? 1 : 0);
				u8 corner_11 = (input.data[(y+s)*stride + (x+s)] == '#' ? 1 : 0);

				umm corners_present = corner_01 + corner_10 + corner_11;

				if (corners_present >= 3)
				{
					square_count += 1;
				}
			}
		}
	}

	umm part1_result = square_count;
	umm part2_result = 0;
	printf("Part 1: %lu\n", part1_result);
	printf("Part 2: %lu\n", part2_result);

	return 0;
}
