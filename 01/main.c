#include "common.h"

void
SwapU64(u64* a, u64* b)
{
	u64 tmp = *a;
	*a = *b;
	*b = tmp;
}

int
main(int argc, char** argv)
{
	String input = LoadInput(argc, argv);

	u64 counters[1000] = {0};

	while (true)
	{
		input = String_SkipWhitespace(input);
		if (input.len <= 0) break;

		u64 number = 0;
		if (!String_EatU64(&input, &number))
		{
			//// ERROR
			fprintf(stderr, "ERROR: input file is not in the correct format\n");
			fprintf(stderr, "%.*s\n", (int)input.len, input.data);
			return 1;
		}

		if (number >= ARRAY_LEN(counters))
		{
			//// ERROR
			fprintf(stderr, "ERROR: input contains numbers outside the expected range\n");
			return 1;
		}

		counters[number] += 1;
	}

	u64 top3[3][2] = {
		[0] = { 0, 0 },
		[1] = { 0, 0 },
		[2] = { 0, 0 },
	};

	u64 bot3[3][2] = {
		[0] = { 0, U64_MAX },
		[1] = { 0, U64_MAX },
		[2] = { 0, U64_MAX },
	};

	for (umm i = 0; i < ARRAY_LEN(counters); ++i)
	{
		u64 number = i;
		u64 freq   = counters[i];

		if (freq == 0) continue;

		for (umm j = 0; j < ARRAY_LEN(top3); ++j)
		{
			if (top3[j][1] < freq)
			{
				SwapU64(&top3[j][0], &number);
				SwapU64(&top3[j][1], &freq);
			}
		}

		number = i;
		freq   = counters[i];

		for (umm j = 0; j < ARRAY_LEN(bot3); ++j)
		{
			if (bot3[j][1] >= freq)
			{
				SwapU64(&bot3[j][0], &number);
				SwapU64(&bot3[j][1], &freq);
			}
		}
	}

	u64 part1_result = 1;
	for (umm i = 0; i < ARRAY_LEN(top3); ++i)
	{
		part1_result *= top3[i][0];
	}

	u64 part2_result = 1;
	for (umm i = 0; i < ARRAY_LEN(bot3); ++i)
	{
		part2_result *= bot3[i][0];
	}

	printf("Part 1: %lu\n", part1_result);
	printf("Part 2: %lu\n", part2_result);

	return 0;
}
