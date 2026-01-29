
#include "pirateasm.h"
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

void main() {
  VM* vm = vm_new();
  StackCell var1, var2;
  vm_new_cell(INTEGER, (Variable) (int64_t) 1, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 41, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, ADDITION, 2);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(INTEGER, (Variable) (int64_t) 1, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 43, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, SUBTRACTION, 2);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(INTEGER, (Variable) (int64_t) 1, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, MULTIPLICATION, 2);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(INTEGER, (Variable) (int64_t) 2, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 84, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, DIVISION, 2);
  vm_native_call(vm, DEBUG, 1);
  
  vm_new_cell(INTEGER, (Variable) (int64_t) 43, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, REMAINDER, 2);
  vm_native_call(vm, DEBUG, 1);
  
  vm_new_cell(INTEGER, (Variable) (int64_t) 2, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 7, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, POWER, 2);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(FLOATING, (Variable) (double) 64, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, SQUARE_ROOT, 1);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(FLOATING, (Variable) (double) 90.0, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, RADIANTS, 1);
  vm_native_call(vm, SIN, 1);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(INTEGER, (Variable) (int64_t) 0, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, COS, 1);
  vm_native_call(vm, DEBUG, 1);
  
  vm_new_cell(FLOATING, (Variable) (double) 45.0, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, RADIANTS, 1);
  vm_native_call(vm, TAN, 1);
  vm_native_call(vm, DEBUG, 1);
  
  vm_new_cell(FLOATING, (Variable) (double) 1.0, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, ASIN, 1);
  vm_native_call(vm, DEGREES, 1);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(FLOATING, (Variable) (double) 0.5, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, ACOS, 1);
  vm_native_call(vm, DEGREES, 1);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(FLOATING, (Variable) (double) 1.0, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, ATAN, 1);
  vm_native_call(vm, DEGREES, 1);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(FLOATING, (Variable) (double) 1, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, LOGARITHM, 1);
  vm_native_call(vm, DEBUG, 1);
  
  vm_new_cell(FLOATING, (Variable) (double) 1, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, EXPONENTIAL, 1);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(FLOATING, (Variable) (double) 42.5, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, FLOOR, 1);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(FLOATING, (Variable) (double) 41.5, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, CEIL, 1);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(FLOATING, (Variable) (double) 41.5, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, ROUND, 1);
  vm_native_call(vm, DEBUG, 1);

  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 24, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, BITWISE_AND, 2);
  vm_native_call(vm, DEBUG, 1); // 8

  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 24, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, BITWISE_OR, 2);
  vm_native_call(vm, DEBUG, 1); // 58

  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, BITWISE_NOT, 1);
  vm_native_call(vm, DEBUG, 1); // -43

  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 24, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, BITWISE_XOR, 2);
  vm_native_call(vm, DEBUG, 1); // 50

  vm_new_cell(INTEGER, (Variable) (int64_t) 2, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 21, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, BITWISE_LEFT_SHIFT, 2);
  vm_native_call(vm, DEBUG, 1); // 84

  vm_new_cell(INTEGER, (Variable) (int64_t) 2, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, BITWISE_RIGHT_SHIFT, 2);
  vm_native_call(vm, DEBUG, 1); // 10

  vm_new_cell(INTEGER, (Variable) (int64_t) 1, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 0, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, LOGIC_AND, 2);
  vm_native_call(vm, DEBUG, 1); // 0

  vm_new_cell(INTEGER, (Variable) (int64_t) 1, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 0, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, LOGIC_OR, 2);
  vm_native_call(vm, DEBUG, 1); // 1

  vm_new_cell(INTEGER, (Variable) (int64_t) 1, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, LOGIC_NOT, 1);
  vm_native_call(vm, DEBUG, 1); // 0

  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, SET_LOCAL, 1);
  vm_native_call(vm, PUSH_LOCAL, 1);
  vm_native_call(vm, DEBUG, 1); // 42
  
  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, SET_GLOBAL, 1);
  vm_native_call(vm, PUSH_GLOBAL, 1);
  vm_native_call(vm, DEBUG, 1); // 42

  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 24, &var2);
  vm_push(vm, var1);
  vm_push(vm, var2);
  vm_native_call(vm, COMPARE, 2);
  vm_native_call(vm, DEBUG, 1); // -1

  // TODO: test jmp, jmpt, jmpf, jmpf
  assert(vm->ip == 0);  
  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_push(vm, var1);
  vm_native_call(vm, JUMP, 1);
  assert(vm->ip == 42);
  
  vm->ip = 0;
  assert(vm->ip == 0);  
  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_push(vm, var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 84, &var2);
  vm_push(vm, var2);
  vm_native_call(vm, COMPARE, 2);
  vm_push(vm, var1);
  vm_native_call(vm, JUMP_IF_TRUE, 2);
  assert(vm->ip == 42);  

  vm->ip = 0;
  assert(vm->ip == 0);  
  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_push(vm, var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var2);
  vm_push(vm, var2);
  vm_native_call(vm, COMPARE, 2);
  vm_push(vm, var1);
  vm_native_call(vm, JUMP_IF_FALSE, 2);
  assert(vm->ip == 42);  

  vm->ip = 0;
  assert(vm->ip == 0);  
  vm_new_cell(INTEGER, (Variable) (int64_t) 42, &var1);
  vm_push(vm, var1);
  vm_new_cell(INTEGER, (Variable) (int64_t) 21, &var2);
  vm_push(vm, var2);
  vm_native_call(vm, COMPARE, 2);
  vm_push(vm, var1);
  vm_native_call(vm, JUMP_IF_NEGATIVE, 2);
  assert(vm->ip == 42);  
}
