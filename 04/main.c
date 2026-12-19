#include "common.h"

umm
BarcodeCost(String barcode)
{
	for (umm cost = 1; cost < barcode.len; ++cost)
	{
		u8 lut[256] = {
			['?'] = 0x00,
			['r'] = 0x01,
			['o'] = 0x02,
			['y'] = 0x04,
			['g'] = 0x08,
			['b'] = 0x10,
			['v'] = 0x20,
		};

		bool match = true;
		for (umm i = 0; i < cost; ++i)
		{
			u8 mask = 0;

			for (umm j = i; j < barcode.len; j += cost)
			{
				mask |= lut[(u8)barcode.data[j]];
			}

			if ((mask & (mask - 1)) != 0)
			{
				match = false;
				break;
			}
		}

		if (match)
		{
			return cost;
		}
	}

	return barcode.len;
}

umm
Part1(String input)
{
	umm sum_cost = 0;

	while (true)
	{
		input = String_SkipWhitespace(input);
		if (input.len <= 0) break;
		
		String line = { .data = input.data, .len = 0 };
		while (line.len < input.len && input.data[line.len] != '\n') ++line.len;

		// whitespace is skipped next iteration
		input.data += line.len;
		input.len  -= line.len;

		sum_cost += BarcodeCost(line);
	}

	return sum_cost;
}

umm
Part2(String input)
{
	String stripped_input = {0};
	stripped_input.data = malloc(input.len);
	ASSERT(stripped_input.data != 0);

	for (umm i = 0; i < input.len; ++i)
	{
		if (input.data[i] != '\n')
		{
			stripped_input.data[stripped_input.len++] = input.data[i];
		}
	}

	return BarcodeCost(stripped_input);
}

int
main(int argc, char** argv)
{
	String input = LoadInput(argc, argv);
	if (input.len > 0 && input.data[input.len-1] == '\n') --input.len;

	umm part1_result = Part1(input);
	umm part2_result = Part2(input);
	printf("Part 1: %lu\n", part1_result);
	printf("Part 2: %lu\n", part2_result);

	return 0;
}
