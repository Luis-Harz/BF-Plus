#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PROGRAM_SIZE 10000
#define TAPE_SIZE 80000

#define DEBUG 0

//Precompute
typedef struct __attribute__((packed)) {
    uint16_t jumptarget : 14;
    uint8_t has_number : 2;
    uint16_t number;
} precomputed_t;

precomputed_t precomputed[MAX_PROGRAM_SIZE];

//Stack
uint16_t stack[MAX_PROGRAM_SIZE];
uint16_t* sp = (uint16_t*)&stack;

//Program
char* prg;
int prg_len = 0;

//Tape
uint8_t tape[TAPE_SIZE];
uint8_t* tape_start = (uint8_t*)&tape;
uint8_t* tape_end = (uint8_t*)(tape + TAPE_SIZE - 1);
uint8_t* ptr = (uint8_t*)&tape;

//Random Message
char* messages[] = { "Faster than your brain btw", "The creator of this uses NixOS btw", "255 + 1 = 0", "Divine language", "The creator of this has divine intellect", "Segmentations Faults tell you you did something wrong", "~9 GIPS", "Luanti > Minecraft", "Brainfuck but +", "Runs really good!", "Can someone make Minecraft in BF+?", "Green != Red", "255 + 1 == 0: true; 255 + 1 = 256: false", "Don't waste time spaming 100 + just type +0100" };

//Banner
char* banner = {
	"    ____  ______  \n"
	"   / __ )/ ____/_ \n"
	"  / __  / /___/ /_\n"
	" / /_/ / __/_  __/\n"
	"/_____/_/   /_/   \n"
};

void precompute() {
	//Precompute Numbers
	for (int i = 0; i < prg_len; i++) {
		if (prg[i + 1] >= '0' && prg[i + 1] <= '9') {
			precomputed[i].has_number = 1;
			precomputed[i].number = (prg[i + 1] - '0') * 1000 + (prg[i + 2] - '0') * 100 + (prg[i + 3] - '0') * 10 + (prg[i + 4] - '0');
		} else {
			//Default
			precomputed[i].has_number = 0;
			if (prg[i] == '+' || prg[i] == '-' || prg[i] == '<' || prg[i] == '>') {
				precomputed[i].number = 1;
			} else if (prg[i] == '?') {
				precomputed[i].number = 255;
			} else {
				precomputed[i].number = 0;
			}
		}
	}

	//Precompute Jumps
	for (int i = 0; i < prg_len; i++) {
		//With Stack
		if (prg[i] == '[') {
			*sp++ = i;	
		}
		if (prg[i] == ']') {
			precomputed[*--sp].jumptarget = i;
			precomputed[i].jumptarget = *sp;
		}
		if (prg[i] == '{') {
			*sp++ = i;
		}
		if (prg[i] == ':') {
			precomputed[*--sp].jumptarget = i;
			*sp++ = i;
		}
		if (prg[i] == '}') {
			precomputed[*--sp].jumptarget = i;
		}
		//Without Stack
		if (prg[i] == '#') {
			if (precomputed[i].has_number) {
				precomputed[i].jumptarget = (prg[i + 1] - '0') * 1000 + (prg[i + 2] - '0') * 100 + (prg[i + 3] - '0') * 10 + (prg[i + 4] - '0');
			} else {
				precomputed[i].jumptarget = 0;
			}
		}

		i += precomputed[i].has_number * 4;
	}
}

void run_debug(int i) {
	printf("==Instruction %d==\n", i);
	printf("Pointer Content: %d\n", *ptr);
	printf("->Char:          %c\n", *ptr);
}

void run() {
	for (int i = 0; i < prg_len; i++) {
		//run_debug(i);
		switch (prg[i]) {
			case '+':
				*ptr += precomputed[i].number;
				break;
			case '-':
				*ptr -= precomputed[i].number;
				break;
			case '=':
				*ptr = precomputed[i].number;
				break;
			case '>':
				if ((ptr + precomputed[i].number) <= tape_end) {
					ptr += precomputed[i].number;
				}
				break;
			case '<':
				if (ptr - precomputed[i].number >= tape_start) {
					ptr -= precomputed[i].number;
				}
				break;
			case '[':
				if (*ptr == 0) {
					i = precomputed[i].jumptarget;
				}
				break;
			case ']':
				if (*ptr != 0) {
					i = precomputed[i].jumptarget;
				}
				break;
			case '{':
				if (*ptr != precomputed[i].number) {
					i = precomputed[i].jumptarget;
				}
				break;
			case ':':
				i = precomputed[i].jumptarget;
				break;
			case '}':
				//Nothing
				break;
			case '?':
				*ptr = rand() % (precomputed[i].number + 1);
				break;
			case '.':
				putchar(*ptr);
				break;
			case ',':
				*ptr = getchar();
				break;
			case '#':
				i = precomputed[i].jumptarget - 1;
				break;
			default:
				//Nothing
				break;
		}

		i += precomputed[i].has_number * 4;
	}
}

void print_info() {
	printf("=====BF-Plus=====\n");
	printf("Tape Size:                    %d\n", TAPE_SIZE);
	printf("->Tape Start:        %p\n", tape_start);
	printf("->Tape End:          %p\n", tape_end);
	printf("Max Program Size:             %d\n", MAX_PROGRAM_SIZE);
	printf("Your random message:\n%s\n", messages[rand() % 14]);
}

void precompute_debug() {
	for (int i = 0; i < prg_len; i++) {
		printf("==Instruction %d==\n", i);
		printf("Symbol:      %c\n", prg[i]);
		printf("Has number:  %d\n", precomputed[i].has_number);
		printf("Number:      %d\n", precomputed[i].number);
		printf("Jump target: %d\n", precomputed[i].jumptarget);
		i += precomputed[i].has_number * 4;
	}
}

char* load_file(const char* filepath, int* out_len) {
    FILE* file = fopen(filepath, "rb");
    if (!file) {
        perror("Failed to open program file");
        exit(1);
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    char* buffer = malloc(size + 1);
    if (!buffer) {
        perror("Failed to allocate program buffer");
        fclose(file);
        exit(1);
    }

    size_t bytes_read = fread(buffer, 1, size, file);
    buffer[bytes_read] = '\0';

    fclose(file);
    if (out_len) *out_len = bytes_read;
    return buffer;
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		printf("Usage: bf <Program>\n");
		return 1;
	}

	srand(time(NULL) ^ getpid());

	FILE* test = fopen(argv[1], "rb");
	int loaded_from_file = 0;	

	if (test) {
		fclose(test);
		prg = load_file(argv[1], &prg_len);
		loaded_from_file = 1;
	} else {
		prg = argv[1];
		prg_len = strlen(prg);
	}

	printf("%s", banner);

	print_info();

	printf("===Precompute===\n");

	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);

	precompute();

	clock_gettime(CLOCK_MONOTONIC, &end);

	double elapsed_ms = (end.tv_sec - start.tv_sec) * 1000.0 + 
		(end.tv_nsec - start.tv_nsec) / 1000000.0;

	printf("Elapsed: %.3f ms\n", elapsed_ms);

	if (DEBUG) { printf("===Precompute Debug===\n"); precompute_debug(); }

	printf("===Execution===\n");

	clock_gettime(CLOCK_MONOTONIC, &start);

	run();

	clock_gettime(CLOCK_MONOTONIC, &end);

	elapsed_ms = (end.tv_sec - start.tv_sec) * 1000.0 + 
		(end.tv_nsec - start.tv_nsec) / 1000000.0;

	printf("Elapsed: %.3f ms\n", elapsed_ms);

	printf("=====END=====\n");

	if (loaded_from_file) free(prg);
	return 0;
}
