#include "common.h"

int
main(int argc, char** argv)
{
	String input = LoadInput(argc, argv);

	umm width = 0;
	for (umm i = 0; i < input.len && input.data[i] != '\n'; ++i) ++width;

	umm height = input.len / width;

	return 0;
}
