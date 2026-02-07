#include "pirateasm.h"

int main(int argc, char** argv) {
  VM* vm = vm_new();
  AssemblerInstruction instructions[64];

  /*
    i = 0
    for:
    if i >= 10 goto exit
    print(i)
    i = i + 1
    goto for
    exit:
    print("exit")
  */
  // set_instruction(vm, instructions, 0, "set-local 0x00 0");
  // set_instruction(vm, instructions, 1, "debug !l:0x00");
  // set_instruction(vm, instructions, 2, "add 1 !l:0x00");
  // set_instruction(vm, instructions, 3, "set-local 0x00 _");
  // set_instruction(vm, instructions, 4, "cmp 10 !l:0x00");
  // set_instruction(vm, instructions, 5, "jmpn _ 1");
  // set_instruction(vm, instructions, 6, "debug 42");
  // set_instruction(vm, instructions, 7, "exit");
  // exec_instructions(vm, instructions, 8);

  /*for num in range(2, 1000):
    is_prime = True

    for divisor in range(2, int(num ** 0.5) + 1):
        if num % divisor == 0:
            is_prime = False
            break

    if is_prime:
        print(num)

    // num = !l:0x00
    // is_prime = !l:0x01
    // divisor = !l:0x02  */
  set_instruction(vm, instructions, 0, "set-local 0x00 2"); // num = 2
  set_instruction(vm, instructions, 1, "set-local 0x01 1"); // is_prime = true
  set_instruction(vm, instructions, 2, "set-local 0x02 2"); // divisor = 2
  set_instruction(vm, instructions, 3, "sqrt !l:0x00"); // sqrt(num)
  set_instruction(vm, instructions, 4, "floor _"); // floor(sqrt(num))
  set_instruction(vm, instructions, 5, "cmp !l:0x02 _"); // floor(sqrt(num)) + 1 == divisor
  set_instruction(vm, instructions, 6, "jmpn _ 13"); // if true goto if-prime
  set_instruction(vm, instructions, 7, "rem !l:0x00 !l:0x02");
  set_instruction(vm, instructions, 8, "jmpf _ 12");
  set_instruction(vm, instructions, 9, "add 1 !l:0x02");
  set_instruction(vm, instructions, 10, "set-local 0x02 _");
  set_instruction(vm, instructions, 11, "jmp 3");
  set_instruction(vm, instructions, 12, "set-local 0x01 0"); 
  set_instruction(vm, instructions, 13, "jmpf !l:0x01 15");
  set_instruction(vm, instructions, 14, "debug !l:0x00");
  set_instruction(vm, instructions, 15, "add 1 !l:0x00");
  set_instruction(vm, instructions, 16, "set-local 0x00 _");
  set_instruction(vm, instructions, 17, "cmp !l:0x00 1000");
  set_instruction(vm, instructions, 18, "jmpf _ 20");
  set_instruction(vm, instructions, 19, "jmp 1");
  set_instruction(vm, instructions, 20, "debug 42");
  set_instruction(vm, instructions, 21, "exit");
    
  
  // set_instruction(vm, instructions, 8, "debug _");
  // set_instruction(vm, instructions, 9, "exit");

  exec_instructions(vm, instructions, 22);
  // vm_print_stack(vm);
  // exec_command(vm, "set-local 0x00 41");
  // exec_command(vm, "add !l:0x00 42");
  // exec_command(vm, "debug _");
  // exec_command(vm, "set-global 0x00 !l:0x00");
  // exec_command(vm, "add !g:0x00 1");
  // exec_command(vm, "debug _");
  // exec_command(vm, "rad 45.0");
  // exec_command(vm, "sin _");
  // exec_command(vm, "debug _");

  /*
  if (argc != 3) {
    printf("USAGE: %s [input.asm] [output.bin]", argv[0]);
    return 1;
  }

  FILE* input_file = fopen(argv[1], "r");
  if (!input_file) {
    printf("ERROR: Cannot open file %s\n", argv[1]);
    return 1;
  }
  uint8_t byte = EOF;
  while (byte = fgetc(input_file) != EOF) {
    printf("byte: %d\n", byte);
  }
  fclose(input_file);
  */

  return 0;
}
