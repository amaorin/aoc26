#include "common.h"

typedef enum Instruction_Kind
{
	InstructionKind_Append,
	InstructionKind_Mul,
	InstructionKind_Div,
	InstructionKind_Oct,
	InstructionKind_Trans,
	INSTRUCTION_KIND_COUNT
} Instruction_Kind;

typedef struct Instruction
{
	Instruction_Kind kind;
	umm a;
	umm b;
} Instruction;

umm
Apply(Instruction inst, umm n)
{
	umm result = 0;

	switch (inst.kind)
	{
		case InstructionKind_Append: result = n*10 + inst.a; break;
		case InstructionKind_Mul:    result = n * inst.a;    break;
		case InstructionKind_Div:    result = n / inst.a;    break;
		case InstructionKind_Oct:
		{
#if 0
			umm mul = 1;

			while (n > 0)
			{
				result += (n & 7)*mul;

				n  >>= 3;
				mul *= 10;
			}
#else
			umm mul = 1;

			for (umm i = 0; i < 5; ++i)
			{
				u8 digit = (n >> (3*i)) & 7;

				result += digit*mul;

				mul *= 10;
			}
#endif
		} break;

		case InstructionKind_Trans:
		{
			umm mul = 1;

			while (true)
			{
				umm digit = n % 10;

				if (digit == inst.a) digit = inst.b;

				result += digit*mul;

				mul *= 10;
				n   /= 10;

				if (n > 0) continue;
				else       break;
			}
		} break;

		default: ASSERT(!"Illegal instruction kind"); break;
	}

	return result;
}

void
Visit(Instruction* instructions, umm instructions_len, u8* visited, umm visited_len, umm acc, s64 max_depth)
{
	//if (max_depth < 0 || acc >= visited_len || visited[acc]) return;
	if (max_depth < 10)
	{
		if (max_depth < 0 || acc >= visited_len) return; //WTF
	}
	else
	{
		if (acc >= visited_len || visited[acc]) return;
	}

	visited[acc] = 1;

	for (umm i = 0; i < instructions_len; ++i)
	{
		umm acc_i = Apply(instructions[i], acc);
		
		Visit(instructions, instructions_len, visited, visited_len, acc_i, max_depth-1);
	}
}

umm
Sum(u8* visited, umm visited_len)
{
	umm result = 0;

	for (umm i = 0; i < visited_len; ++i)
	{
		result += (visited[i] ? i : 0);
	}

	return result;
}

umm
Part1(Instruction* instructions, umm instructions_len)
{
	u8 visited[10000] = {0};

	Visit(instructions, instructions_len, &visited[0], ARRAY_LEN(visited), 0, 3);

	return Sum(visited, ARRAY_LEN(visited));
}

umm
Part2(Instruction* instructions, umm instructions_len)
{
	u8 visited[10000] = {0};

	Visit(instructions, instructions_len, &visited[0], ARRAY_LEN(visited), 0, S64_MAX);

	return Sum(visited, ARRAY_LEN(visited));
}

int
main(int argc, char** argv)
{
	String input = LoadInput(argc, argv);

	Instruction instructions[16] = {0};
	umm instructions_len         = 0;

	while (true)
	{
		input = String_SkipWhitespace(input);
		if (input.len <= 0) break;

		ASSERT(instructions_len < ARRAY_LEN(instructions));
		Instruction* inst = &instructions[instructions_len++];

		umm a = 0, b = 0;
		if      (String_EatF(&input, "[*%u]",    &a))     *inst = (Instruction){ .kind = InstructionKind_Mul,    .a = a };
		else if (String_EatF(&input, "[/%u]",    &a))     *inst = (Instruction){ .kind = InstructionKind_Div,    .a = a };
		else if (String_EatF(&input, "[%u]",     &a))     *inst = (Instruction){ .kind = InstructionKind_Append, .a = a };
		else if (String_EatF(&input, "[%u->%u]", &a, &b)) *inst = (Instruction){ .kind = InstructionKind_Trans,  .a = a, .b = b };
		else if (String_EatF(&input, "[bksp]"))           *inst = (Instruction){ .kind = InstructionKind_Div,    .a = 10 };
		else if (String_EatF(&input, "[oct]"))            *inst = (Instruction){ .kind = InstructionKind_Oct };
		else NOT_IMPLEMENTED;
	}

	umm part1_result = Part1(instructions, instructions_len);
	umm part2_result = Part2(instructions, instructions_len);
	printf("Part 1: %lu\n", part1_result);
	printf("Part 2: %lu\n", part2_result);

	return 0;
}
