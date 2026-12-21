#include "common.h"

umm
OctMax4095(umm n)
{
  return (  ((n >> 0) & 7) * 1
					+ ((n >> 3) & 7) * 10
					+ ((n >> 6) & 7) * 100
					+ ((n >> 9) & 7) * 1000);
}

umm
Oct(umm n)
{
	umm mul    = 1;
	umm result = 0;

	while (n > 0)
	{
		result += (n & 7) * mul;

		mul *= 10;
		n  >>= 3;
	}

	return result;
}

umm
Dec(umm n)
{
	umm mul    = 1;
	umm result = 0;

	while (n > 0)
	{
		result += (n % 10) * mul;

		mul <<= 3;
		n    /= 10;
	}

	return result;
}

umm
Log10(umm n)
{
	umm result = 0;

	while (true)
	{
		n /= 10;
		if (n == 0) break;

		result += 1;
		continue;
	}

	return result;
}

void
BoundCheck()
{
	for (umm i = 0; i < 10000; ++i)
	{
		ASSERT(i >= 4096 || OctMax4095(i) == Oct(i));

		ASSERT(Dec(Oct(i)) == i);
		ASSERT(Log10(i) + 2 >= Log10(Oct(i)));
	}
}

umm
Transpose(umm n, umm a, umm b)
{
	umm result = 0;
	umm mul    = 1;

	while (true)
	{
		umm digit = n % 10;

		if (digit == a) digit = b;

		result += digit*mul;

		mul *= 10;
		n   /= 10;

		if (n > 0) continue;
		else       break;
	}

	return result;
}

void
TransposeCheck()
{
	for (umm i = 0; i < 10000; ++i)
	{
		umm a = ((i + 411) % 17) % 10;
		umm b = ((i + 501) % 13) % 10;
		umm t = Transpose(i, a, b);
		printf("%lu : %lu -> %lu : %lu\n", i, a, b, t);
	}
}

typedef enum Instruction_Kind
{
	Instruction_Append,
	Instruction_Mul,
	Instruction_Div,
	Instruction_Oct,
	Instruction_Trans,
	INSTRUCTION_COUNT
} Instruction_Kind;

char* InstructionNames[INSTRUCTION_COUNT] = {
	[Instruction_Append] = "Append",
	[Instruction_Mul]    = "Mul",
	[Instruction_Div]    = "Div",
	[Instruction_Oct]    = "Oct",
	[Instruction_Trans]  = "Trans",
};

typedef struct Instruction
{
	Instruction_Kind kind;
	umm a;
	umm b;
} Instruction;

Instruction*
ParseInstructions(String input, umm* instructions_len)
{
	*instructions_len = 0;

	umm instructions_cap = 100;
	Instruction* result = malloc(sizeof(Instruction)*instructions_cap);

	while (true)
	{
		input = String_SkipWhitespace(input);
		if (input.len <= 0) break;

		ASSERT(*instructions_len < instructions_cap);
		Instruction* inst = &result[*instructions_len];
		*instructions_len += 1;

		ASSERT(input.data[0] == '[');
		input.data += 1;
		input.len  -= 1;

		ASSERT(input.len > 0);
		char c = input.data[0];

		if (c == '*')
		{
			input.data += 1;
			input.len  -= 1;

			umm a = 0;
			ASSERT(String_EatU64(&input, &a));

			*inst = (Instruction){
				.kind = Instruction_Mul,
				.a    = a,
			};
		}
		else if (c == '/')
		{
			input.data += 1;
			input.len  -= 1;

			umm a = 0;
			ASSERT(String_EatU64(&input, &a));

			*inst = (Instruction){
				.kind = Instruction_Div,
				.a    = a,
			};
		}
		else if (c == 'o')
		{
			ASSERT(String_EatPrefix(&input, STRING("oct")));

			*inst = (Instruction){
				.kind = Instruction_Oct,
			};
		}
		else if (c == 'b')
		{
			ASSERT(String_EatPrefix(&input, STRING("bksp")));

			*inst = (Instruction){
				.kind = Instruction_Div,
				.a    = 10,
			};
		}
		else
		{
			umm a = 0;
			ASSERT(String_EatU64(&input, &a));

			if (input.len > 0 && input.data[0] == '-')
			{
				ASSERT(input.len > 1 && input.data[1] == '>');
				input.data += 2;
				input.len  -= 2;

				umm b = 0;
				ASSERT(String_EatU64(&input, &b));

				*inst = (Instruction){
					.kind = Instruction_Trans,
					.a    = a,
					.b    = b,
				};
			}
			else
			{
				*inst = (Instruction){
					.kind = Instruction_Append,
					.a    = a,
				};
			}
		}

		ASSERT(input.len > 0 && input.data[0] == ']');
		input.data += 1;
		input.len  -= 1;
	}

	return result;
}

umm
Apply(Instruction inst, umm n)
{
	switch (inst.kind)
	{
		case Instruction_Append: return n*10 + inst.a;
		case Instruction_Mul:    return n * inst.a;
		case Instruction_Div:    return n / inst.a;
		case Instruction_Oct:    return Oct(n);
		case Instruction_Trans:  return Transpose(n, inst.a, inst.b);
		default: ASSERT(!"NOT_IMPLEMENTED"); return 0;
	}
}

void
PrintInstruction(Instruction inst)
{
	printf("[");
	switch (inst.kind)
	{
		case Instruction_Append: printf("%lu", inst.a); break;
		case Instruction_Mul:    printf("*%lu", inst.a); break;
		case Instruction_Div:    (inst.a == 10 ? printf("bksp") : printf("/%lu", inst.a)); break;
		case Instruction_Oct:    printf("oct"); break;
		case Instruction_Trans:  printf("%lu->%lu", inst.a, inst.b); break;
		default: ASSERT(!"NOT_IMPLEMENTED"); break;
	}
	printf("]");
}

umm
Part1(String input)
{
	umm instructions_len = 0;
	Instruction* instructions = ParseInstructions(input, &instructions_len);

	u8 visited[1000] = {0};

	for (umm i = 0; i < instructions_len; ++i)
	{
		for (umm j = 0; j < instructions_len; ++j)
		{
			for (umm k = 0; k < instructions_len; ++k)
			{
				umm acc = 0;
				acc = Apply(instructions[i], acc);
				acc = Apply(instructions[j], acc);
				acc = Apply(instructions[k], acc);

				/*
				if (instructions[i].kind == Instruction_Trans || instructions[j].kind == Instruction_Trans || instructions[k].kind == Instruction_Trans)
				{
					PrintInstruction(instructions[i]);
					printf(" ");
					PrintInstruction(instructions[j]);
					printf(" ");
					PrintInstruction(instructions[k]);
					printf(" = %lu\n", acc);
				}*/

				ASSERT(acc < ARRAY_LEN(visited));
				visited[acc] = 1;
			}
		}
	}

	umm sum = 0;

	for (umm i = 0; i < ARRAY_LEN(visited); ++i)
	{
		sum += (visited[i] ? i : 0);
	}

	return sum;
}

void
Part2Visitor(Instruction* instructions, umm instructions_len, u8* visited, umm acc, umm i)
{
	umm acc_i = Apply(instructions[i], acc);

	if (acc_i >= 10000) return;

	if (visited[acc_i]) return;
	visited[acc_i] = 1;

	for (umm j = 0; j < instructions_len; ++j)
	{
		Part2Visitor(instructions, instructions_len, visited, acc_i, j);
	}
}

umm
Part2(String input)
{
	umm instructions_len = 0;
	Instruction* instructions = ParseInstructions(input, &instructions_len);

	u8 visited[10000] = {0};

	for (umm i = 0; i < instructions_len; ++i)
	{
		Part2Visitor(instructions, instructions_len, &visited[0], 0, i);
	}

	umm sum = 0;

	for (umm i = 0; i < ARRAY_LEN(visited); ++i)
	{
		sum += (visited[i] ? i : 0);
	}

	return sum;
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
