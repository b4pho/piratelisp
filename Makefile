piratelisp: piratelisp.h main.c
	gcc -O3 main.c -o piratelisp

pirateasm: pirateasm.h asm.c
	gcc -O3 asm.c -lm -o pirateasm

asm_tests: pirateasm.h asm_tests.c
	gcc -O3 asm_tests.c -lm -o tests
