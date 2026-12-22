#include "common.h"

umm
Part1(String input, umm width, umm height, umm stride)
{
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

	return square_count;
}

umm
Part2(String input, smm width, smm height, smm stride)
{
	umm square_count = 0;

	for (smm y = 0; y < height; ++y)
	{
		for (smm x = 0; x < width; ++x)
		{
			if (input.data[y*stride + x] != '#') continue;

			smm limit_x = width;
			smm limit_y = height;

			smm limit = limit_x;
			if (limit_y < limit) limit = limit_y;

			for (smm s = 1; s < limit; ++s)
			{
				for (smm d = 0; d < s; ++d)
				{
					smm corners[4][2] = {
						[0] = {       0,     0 },
						[1] = {      -d, s - d },
						[2] = {   s - d,     d },
						[3] = { s - 2*d,     s },
					};

					umm corner_count = 0;
					for (umm i = 0; i < ARRAY_LEN(corners); ++i)
					{
						smm cx = x + corners[i][0];
						smm cy = y + corners[i][1];

						if (cx >= 0 && cx <= width && cy >= 0 && cy <= height)
						{
							corner_count += (input.data[cy*stride + cx] == '#' ? 1 : 0);
						}
					}

					if (corner_count == 4) ++square_count;
				}
			}
		}
	}

	return square_count;
}

int
main(int argc, char** argv)
{
	String input = LoadInput(argc, argv);

	umm width = 0;
	for (umm i = 0; i < input.len && input.data[i] != '\n'; ++i) ++width;

	umm stride = width + 1;
	umm height = (input.len + sizeof('\n')) / stride;

	umm part1_result = Part1(input, width, height, stride);
	umm part2_result = Part2(input, (smm)width, (smm)height, (smm)stride);
	printf("Part 1: %lu\n", part1_result);
	printf("Part 2: %lu\n", part2_result);

	return 0;
}

/*

// 0...1  0 0,0   0,0
// .....  1 4,0   4,0    s - d, d
// .....  2 0,4   0,4       -d, s - d
// .....  3 4,4   4,4  s - 2*d, s
// 2...3
// 
// .0...  0 1,0   0,0
// ....1  1 4,1   3,1
// .....  2 0,3  -1,3
// 2....  3 3,4   2,4
// ...3.
// 
// ..0..  0 2,0   0,0
// .....  1 4,2   2,2
// 2...1  2 0,2  -2,2
// .....  3 2,4   0,4
// ..3..
// 
// ...0.  0 3,0   0,0
// 2....  1 4,3   1,3
// .....  2 0,1  -3,1
// ....1  3 1,4  -2,4
// .3...


umm
Part2Diagram(String input, smm width, smm height, smm stride)
{
	smm s  = 7;

	for (smm d = 0; d < s; ++d)
	{
		printf("\n%ld v-v-v-v-v-v-v-v-v-v-v-v-v-v-v-v\n", d);

		for (smm y = -height*2; y < height + height*2; ++y)
		{
			for (smm x = -width*2; x < width + width*2; ++x)
			{
//			smm corners[][2] = {
//				[0] = { cx + d,     cy         },
//				[1] = { cx,         cy + s - d },
//				[2] = { cx + s,     cy + d     },
//				[3] = { cx + s - d, cy + s     },
//			};

				smm corners[][2] = {
					[0] = {       0,     0 },
					[1] = {      -d, s - d },
					[2] = {   s - d,     d },
					[3] = { s - 2*d,     s },
				};

				bool is_corner = false;
				for (umm i = 0; i < ARRAY_LEN(corners); ++i) is_corner = (is_corner || (x == corners[i][0] && y == corners[i][1]));

				if (is_corner) printf("\033[0;32m@\033[0;0m");
				else           printf((y >= 0 && y <= s && x >= 0 && x <= s ? "." : " "));
			}

			printf("\n");
		}
	}

	return 0;
}
*/
