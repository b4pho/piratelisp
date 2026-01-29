#include "pirateasm.h"

int main(int argc, char** argv) {
  VM* vm = vm_new();
  exec_command(vm, "set-local 0x01 41");
  exec_command(vm, "add !l:0x01 !l:0x01 42");
  exec_command(vm, "debug !l:0x01");
  exec_command(vm, "set-global 0x01 !l:0x01");
  exec_command(vm, "add !g:0x01 !g:0x01 1");
  exec_command(vm, "debug !g:0x01");
  exec_command(vm, "rad #? 90");
  exec_command(vm, "sin #? #?");
  exec_command(vm, "debug #?");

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
