#include "common.h"

int
main(int argc, char** argv)
{
	String input = LoadInput(argc, argv);
	if (input.len > 0 && input.data[input.len-1] == '\n') --input.len;

	u8 colors[256] = {
		['r'] = 0,
		['o'] = 1,
		['y'] = 2,
		['g'] = 3,
		['b'] = 4,
		['v'] = 5,
	};

	umm distances[ARRAY_LEN(colors)][ARRAY_LEN(colors)] = {0};

	for (umm j = 0; j < ARRAY_LEN(colors); ++j)
	{
		for (umm i = 0; i < ARRAY_LEN(colors); ++i)
		{
			int distance = i - j;
			if (distance <= 0) distance += 6;

			distances[j][i] = (umm)distance;
		}
	}

	umm part1_result = 0;

	umm color_counters[6] = {0};

	u8 color = 0;
	for (umm i = 0; i < input.len; ++i)
	{
		u8 next_color = colors[(u8)input.data[i]];

		umm distance = distances[color][next_color];
		++color_counters[next_color];

		color = next_color;

		part1_result += distance;
	}

	umm part2_result = color_counters[0]*6;

	for (umm i = 5, j = 0; i > 0; --i)
	{
		if (color_counters[i] > 0)
		{
			part2_result += distances[j][i] + (color_counters[i]-1)*6;
			j = i;
		}
	}

	printf("Part 1: %lu\n", part1_result);
	printf("Part 2: %lu\n", part2_result);

	return 0;
}
