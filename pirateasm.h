#ifndef PIRATEASM_H
#define PIRATEASM_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <inttypes.h>
#include <string.h>

// STACK_SIZE: 8 MB
#define STACK_SIZE 8388608 

#define MAX_CALL_FRAMES 65536

#define MAX_NATIVE_FUNCTIONS 256

#define MAX_EXTENDED_FUNCTIONS 65536

#define MAX_LOCALS 256

#define MAX_GLOBALS 65536

typedef char tag[8];
typedef unsigned char* string;
typedef void* array;
typedef void* list;
typedef void* set;
typedef void* hashmap;

typedef union {
  int64_t integer;
  double floating;
  unsigned char character;
  tag tag;
  bool boolean;
  void* pointer;
  string string;
} Variable;

typedef enum {
  INTEGER,
  FLOATING,
  CHARACTER,
  TAG,
  BOOLEAN,
  POINTER,
  ARRAY,
  LIST,
  SET,
  HASHMAP,
  STRING,
  INTEGER_PTR,
  FLOATING_PTR,
  CHARACTER_PTR,
  TAG_PTR,
  BOOLEAN_PTR
} VariableType;

typedef struct {
  VariableType type;
  Variable value;
} StackCell;

typedef struct {
  size_t start;
  size_t return_pointer;
} CallFrame;

typedef struct {
  CallFrame call_frames[MAX_CALL_FRAMES];
  StackCell globals[MAX_GLOBALS];
  StackCell stack[STACK_SIZE];
  size_t sp; // stack pointer
  size_t fp; // frame pointer
  size_t ip; // instruction pointer
} VM;

void vm_print_stack(VM* vm) {
  printf("\nSTACK\n");
  for (size_t i = 0; i < 256 + vm->fp + vm->sp; i++) {
    StackCell cell = vm->stack[i];
    string data = (string) &(cell.value);    
    printf("%08lu - %02hhX %02hhX %02hhX %02hhX %02hhX %02hhX %02hhX %02hhX    ", i, data[0], data[1], data[2], data[3], data[4], data[5], data[6], data[7]);
    switch (cell.type) {
      case INTEGER:
        printf("INTEGER: %" PRId64 "\n", (long int) cell.value.integer);
        break;
      case FLOATING:
        printf("FLOATING: %lf\n", (double) cell.value.floating);
        break;
      case STRING:
        printf("STRING: %s\n", (string) cell.value.string);
        break;
      case CHARACTER:
        printf("CHARACTER: %c\n", (unsigned char) cell.value.character);
        break;
      case TAG:
        printf("TAG: %.8s\n", (unsigned char*) cell.value.tag);
        break;
      case BOOLEAN:
        printf("BOOLEAN: %s\n", ((bool) cell.value.boolean) ? "True" : "False");
        break;
      default:
        printf("(POINTER): %p\n", (void*) &cell.value.pointer);
    }
  }
  printf("\n");
}

inline void vm_new_cell(VariableType type, Variable value, StackCell* cell) {
  cell->type = type;
  cell->value = value;
}

void print_variable(StackCell cell) {
  char* type;
  char value[256];
  switch (cell.type) {
    case INTEGER:
      type = "INTEGER";
      sprintf(value, "%" PRId64, cell.value.integer);
      break;
    case FLOATING:
      type = "FLOATING";
      sprintf(value, "%lf", cell.value.floating);
      break;
    case CHARACTER:
      type = "CHARACTER";
      sprintf(value, "%c", cell.value.character);
      break;
    case BOOLEAN:
      type = "BOOLEAN";
      printf(value, "%s", cell.value.boolean ? "true" : "false");
      break;
    case TAG:
      type = "TAG";
      sprintf(value, "%.8s", cell.value.tag);
      break;
    case INTEGER_PTR:
    case FLOATING_PTR:
    case CHARACTER_PTR:
    case BOOLEAN_PTR:
    case POINTER:
      type = "POINTER";
      sprintf(value, "%x", cell.value.integer); 
      break;
    default:
      type = "UNKNOWN";
      sprintf(value, "?");
  }
  printf("(%s) %s\n", type, value);
}

VM* vm_new() {
  VM* vm = malloc(sizeof(VM));
  vm->sp = 0;
  vm->fp = 0;
  return vm;
}

typedef int (*Function)(VM *vm, int arg_count);

void vm_defer_primitive_pointer(VM* vm, StackCell* cell) {
  switch (cell->type) {
    case INTEGER_PTR:
      cell->type = INTEGER;
      cell->value = vm->stack[cell->value.integer].value;
      break;
    case FLOATING_PTR:
      cell->type = FLOATING;
      cell->value = vm->stack[cell->value.integer].value;
      break;
    case CHARACTER_PTR:
      cell->type = CHARACTER;
      cell->value = vm->stack[cell->value.integer].value;
      break;
    case TAG_PTR:
      cell->type = TAG;
      cell->value = vm->stack[cell->value.integer].value;
      break;
    case BOOLEAN_PTR:
      cell->type = BOOLEAN;
      cell->value = vm->stack[cell->value.integer].value;
      break;
  }
}

void vm_reverse(VM* vm, size_t count) {
  for (size_t i = 1; i < count; i++) {
    StackCell temp = vm->stack[vm->fp + 256 + vm->sp-i];
    vm->stack[vm->fp + 256 + vm->sp - i] = vm->stack[vm->fp + 256 + vm->sp - (count - i + 1)];
    vm->stack[vm->fp + 256 + vm->sp - (count - i + 1)] = temp;
  }
}

void vm_push(VM* vm, StackCell cell) {
  vm_defer_primitive_pointer(vm, &cell);
  vm->stack[vm->fp + 256 + vm->sp++] = cell;
}

StackCell vm_pop(VM* vm) {
  return vm->stack[vm->fp + 256 + --(vm->sp)];
}

void vm_set_local(VM* vm, StackCell cell, unsigned int index) {
  vm->stack[vm->fp + index] = cell;
}

void vm_set_global(VM* vm, StackCell cell, unsigned int index) {
  vm->globals[index] = cell;
}

void vm_push_local(VM* vm, uint8_t index) {
  size_t pos = vm->fp + index;
  vm_push(vm, vm->stack[pos]);
}

void vm_push_global(VM* vm, size_t index) {
  vm_push(vm, vm->globals[index]);
}

int fn_dbg(VM* vm, int argc) {
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      printf("%" PRId64 "\n", var.value.integer);
      break;
    case FLOATING:
      printf("%lf\n", var.value.floating);
      break;
    default:
      printf("Type not defined\n");
  }
  return 0;
}

int fn_add(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer += var2.value.integer;
      break;
    case FLOATING:
      var.value.floating += var2.value.floating;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_sub(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer -= var2.value.integer;
      break;
    case FLOATING:
      var.value.floating -= var2.value.floating;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_mul(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer *= var2.value.integer;
      break;
    case FLOATING:
      var.value.floating *= var2.value.floating;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_div(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer /= var2.value.integer;
      break;
    case FLOATING:
      var.value.floating /= var2.value.floating;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_rem(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var2 = vm_pop(vm);
  StackCell var = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      // printf("%d = %d (%d)\n", var.value.integer, var2.value.integer, var.value.integer % var2.value.integer);
      var.value.integer %= var2.value.integer;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_pow(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer = pow(var.value.integer, var2.value.integer);
      break;
    case FLOATING:
      var.value.floating = pow(var.value.floating, var2.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_sqrt(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = sqrt(var.value.integer);
      break;
    case FLOATING:
      var.value.floating = sqrt(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_sin(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = sin(var.value.integer);
      break;
    case FLOATING:
      var.value.floating = sin(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_cos(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = cos(var.value.integer);
      break;
    case FLOATING:
      var.value.floating = cos(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_tan(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = tan(var.value.integer);
      break;
    case FLOATING:
      var.value.floating = tan(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_asin(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = asin(var.value.integer);
      break;
    case FLOATING:
      var.value.floating = asin(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_acos(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = acos(var.value.integer);
      break;
    case FLOATING:
      var.value.floating = acos(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_atan(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = atan(var.value.integer);
      break;
    case FLOATING:
      var.value.floating = atan(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_deg(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = (int64_t) ((double) (var.value.integer) * (180.0 / M_PI));
      break;
    case FLOATING:
      var.value.floating = (var.value.floating) * (180.0 / M_PI);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_rad(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = (int64_t) ((double) (var.value.integer) * (M_PI / 180.0));
      break;
    case FLOATING:
      var.value.floating = (var.value.floating) * (M_PI / 180.0);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_log(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = log(var.value.integer);
      break;
    case FLOATING:
      var.value.floating = log(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_exp(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = exp(var.value.integer);
      break;
    case FLOATING:
      var.value.floating = exp(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_floor(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case FLOATING:
      var.value.floating = floor(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_ceil(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case FLOATING:
      var.value.floating = ceil(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_round(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case FLOATING:
      var.value.floating = round(var.value.floating);
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_band(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer &= var2.value.integer;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_bor(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer |= var2.value.integer;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_bnot(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = ~var.value.integer;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_bxor(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer ^= var2.value.integer;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_lshift(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer = var.value.integer << var2.value.integer;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_rshift(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer = var.value.integer >> var2.value.integer;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_and(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer = var.value.integer && var2.value.integer;
      break;
    case FLOATING:
      var.value.floating = var.value.floating && var2.value.floating;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_or(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer = var.value.integer || var2.value.integer;
      break;
    case FLOATING:
      var.value.floating = var.value.floating || var2.value.floating;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_not(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      var.value.integer = !var.value.integer;
      break;
    case FLOATING:
      var.value.floating = !var.value.floating;
      break;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_setl(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var2.type != INTEGER) {
    return -2;
  }
  uint8_t index = (unsigned int) var2.value.integer;
  vm_set_local(vm, var, index);
  vm_new_cell(INTEGER, (Variable) (int64_t) index, &var2);
  return 0;
}

int fn_setg(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var2.type != INTEGER) {
    return -2;
  }
  size_t index = (unsigned int) var2.value.integer;
  vm_set_global(vm, var, index);
  vm_new_cell(INTEGER, (Variable) (int64_t) index, &var2);
  return 0;
}

int fn_pushl(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  vm_push_local(vm, (size_t) var.value.integer);
  return 1;
}

int fn_pushg(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  vm_push_global(vm, (size_t) var.value.integer);
  return 1;
}

int fn_cmp(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
      var.value.integer = (var.value.integer > var2.value.integer) - (var.value.integer < var2.value.integer);
      break;
    case FLOATING:
      var.value.floating = (var.value.floating > var2.value.floating) - (var.value.floating < var2.value.floating);
      break;
    case BOOLEAN:
      var.value.boolean = var.value.boolean - var2.value.boolean;
    default:
  }
  vm_push(vm, var);
  return 1;
}

int fn_jmp(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  switch (var.type) {
    case INTEGER:
      size_t pos = (size_t) var.value.integer;
      vm->ip = pos;
      break;
    default:
  }
  return 0;
}

int fn_jmpt(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != INTEGER) {
    return -2;
  }
  switch (var2.type) {
    case INTEGER:
      if (var2.value.integer == 1) {
        vm->ip = var.value.integer;
      }
      break;
    case BOOLEAN:
      if (var2.value.boolean == true) {
        vm->ip = var.value.integer;
      }
    default:
  }
  return 0;
}

int fn_jmpf(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != INTEGER) {
    return -2;
  }
  switch (var2.type) {
    case INTEGER:
      if (var2.value.integer == 0) {
        vm->ip = var.value.integer;
      }
      break;
    case BOOLEAN:
      if (var2.value.boolean == false) {
        vm->ip = var.value.integer;
      }
    default:
  }
  return 0;
}

int fn_jmpn(VM* vm, int argc) {
  if (argc != 2) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != INTEGER) {
    return -2;
  }
  switch (var2.type) {
    case INTEGER:
      if (var2.value.integer == -1) {
        vm->ip = var.value.integer;
      }
      break;
    default:
  }
  return 0;
}

// int fn_exit(VM* vm, int argc) {
//   // the exit command is only used to stop the execution but doesn't affect the vm state
//   return 0;
// }

typedef enum {
  DEBUG,
  ADDITION,
  SUBTRACTION,
  MULTIPLICATION,
  DIVISION,
  REMAINDER,
  POWER,
  SQUARE_ROOT,
  SIN,
  COS,
  TAN,
  ASIN,
  ACOS,
  ATAN,
  DEGREES,
  RADIANTS,
  LOGARITHM,
  EXPONENTIAL,
  FLOOR,
  CEIL,
  ROUND,
  BITWISE_AND,
  BITWISE_OR,
  BITWISE_NOT,
  BITWISE_XOR,
  BITWISE_LEFT_SHIFT,
  BITWISE_RIGHT_SHIFT,
  LOGIC_AND,
  LOGIC_OR,
  LOGIC_NOT,
  SET_LOCAL,
  SET_GLOBAL,
  PUSH_LOCAL,
  PUSH_GLOBAL,
  COMPARE,
  JUMP,
  JUMP_IF_TRUE,      // 1 = TRUE
  JUMP_IF_FALSE,     // 0 = FALSE
  JUMP_IF_NEGATIVE,  // -1
  EXIT 
} Opcode;

Function nativeFn[MAX_NATIVE_FUNCTIONS] = {
  fn_dbg,      
  fn_add,      
  fn_sub,      
  fn_mul,      
  fn_div,      
  fn_rem,      
  fn_pow,      
  fn_sqrt,     
  fn_sin,      
  fn_cos,      
  fn_tan,      
  fn_asin,     
  fn_acos,     
  fn_atan,     
  fn_deg,
  fn_rad,
  fn_log,      
  fn_exp,      
  fn_floor,    
  fn_ceil,     
  fn_round,    
  fn_band,     
  fn_bor,      
  fn_bnot,     
  fn_bxor,     
  fn_lshift,   
  fn_rshift,   
  fn_and,      
  fn_or,       
  fn_not,         
  fn_setl,
  fn_setg,
  fn_pushl,
  fn_pushg, 
  fn_cmp,      
  fn_jmp,      
  fn_jmpt,     
  fn_jmpf,
  fn_jmpn,
  // fn_call,     
  // fn_apply,    
  // fn_eval,     
  /*
  fn_strnew,   
  fn_strlen,   
  fn_strcpy,   
  fn_strcmp,   
  fn_strcat,   
  fn_strsub,   
  fn_strexp,   
  fn_lstnew,   
  fn_lstlen,   
  fn_lstcpy,   
  fn_lstadd,   
  fn_lstrem,   
  fn_lstfnd,   
  fn_lstget,   
  fn_lstput,   
  fn_arrnew,   
  fn_arradd,   
  fn_arrget,   
  fn_arrput,   
  fn_arrrem,   
  fn_arrcpy,   
  fn_arrlen,   
  fn_arrfnd,   
  fn_setnew,   
  fn_setcpy,   
  fn_setlen,   
  fn_setadd,   
  fn_setrem,   
  fn_setfnd,   
  fn_setget,   
  fn_hshnew,   
  fn_hshlen,   
  fn_hshhas,   
  fn_hshrem,   
  fn_hshget,   
  fn_hshput,   
  fn_hshcpy,   
  */
};

Function* extendedFn[MAX_EXTENDED_FUNCTIONS];

int vm_native_call(VM* vm, size_t index, size_t arg_count) {
  return nativeFn[index](vm, arg_count);  
}

////////////////////////////////////////////////////////////a

// typedef enum {xxxx
//   GLOBAL,
//   LOCAL,
//   STACKss
// } AssemblerOutputType;

// typedef struct {
//   AssemblerOutputType type;
//   size_t index;
// } AssemblerOutput;

typedef struct {
  Opcode opcode;
  bool ignored_variables[2];
  StackCell variables[2];
} AssemblerInstruction;

void print_instruction(AssemblerInstruction instruction) {
  printf("OPCODE %lu:\n\t", instruction.opcode);
  print_variable(instruction.variables[0]);
  printf("\t");
  print_variable(instruction.variables[1]); 
}

VariableType variable_type_from_prefix(unsigned char ch) {
  VariableType type;
  switch (ch) {
    case '!':
      type = INTEGER_PTR;
      break;
    case '#':
      type = FLOATING_PTR;
      break;
    case '$':
      type = STRING;
      break;
    case 'c':
      type = CHARACTER_PTR;
      break;
    case 't':
      type = TAG_PTR;
      break;
    case 'b':
      type = BOOLEAN_PTR;
      break;
    default:
      type = POINTER;
  }
  return type;
}

bool parse_value(const unsigned char* variable, StackCell* cell) {
  int n;
  unsigned int data_h;
  int64_t data_i;
  double data_f;
  if (sscanf(variable, "%" PRId64 "%n", &data_i, &n) == 1 && variable[n] == '\0') {
    cell->type = INTEGER;
    cell->value = (Variable) data_i;
    // printf("(INT) %s %" PRId64 "\n", variable, data_i);
    return true;
  } else if (sscanf(variable, "%x%n", &data_h, &n) == 1 && variable[n] == '\0') {
    cell->type = INTEGER;
    cell->value = (Variable) (int64_t) data_h;
    // printf("(HEX) %s %u\n", variable, data_h);
    return true;
  } else if (sscanf(variable, "%lf%n", &data_f, &n) == 1 && variable[n] == '\0') {
    cell->type = FLOATING;
    cell->value = (Variable) data_f;
    // printf("(FLOAT) %s %lf\n", variable, data_f);
    return true;
  } else {
    return false;
  }
}

bool parse_variable(VM* vm, const unsigned char* variable, StackCell* cell) {
  char type_char, scope_char;
  unsigned int index;
  int result = sscanf(variable, "%c%c:%x", &type_char, &scope_char, &index);
  if (result == 3) { 
    cell->type = variable_type_from_prefix(type_char);
    switch (scope_char) {
      case 'l':
        cell->value = (Variable) (int64_t) (vm->fp + index);
        break;
      case 'g':
        cell->value = (Variable) (int64_t) index;
        break;
      default:
        // error?
        return false;
    }
    // print_variable(*cell);
    return true;
  } else {
    return parse_value(variable, cell);
  }
}

void parse_command(VM* vm, const unsigned char* command, AssemblerInstruction* instruction) {
  int tokens_count = 0;
  for (size_t i = 0, start = 0; i <= strlen(command); i++) {
    if (command[i] == ' ' || command[i] == '\t' || command[i] == '\n' || command[i] == '\r' || command[i] == '\0') {
      if (i-start > 0) {
        unsigned char token[256] = {0};
        sprintf(token, "%.*s", i-start, command + start);
        // printf("token: %s %d\n", token, tokens_count);
        if (tokens_count == 0) {
          if (strcmp(token, "set-local") == 0) {
            instruction -> opcode = SET_LOCAL;
          } else if (strcmp(token, "set-global") == 0) {
            instruction -> opcode = SET_GLOBAL;
          } else if (strcmp(token, "debug") == 0) {
            instruction -> opcode = DEBUG;
          } else if (strcmp(token, "add") == 0) {
            instruction -> opcode = ADDITION;
          } else if (strcmp(token, "sub") == 0) {
            instruction -> opcode = SUBTRACTION;
          } else if (strcmp(token, "mul") == 0) {
            instruction -> opcode = MULTIPLICATION;
          } else if (strcmp(token, "div") == 0) {
            instruction -> opcode = DIVISION;
          } else if (strcmp(token, "rem") == 0) {
            instruction -> opcode = REMAINDER;
          } else if (strcmp(token, "rad") == 0) {
            instruction -> opcode = RADIANTS;
          } else if (strcmp(token, "deg") == 0) {
            instruction -> opcode = DEGREES;
          } else if (strcmp(token, "sin") == 0) {
            instruction -> opcode = SIN;
          } else if (strcmp(token, "cos") == 0) {
            instruction -> opcode = COS;
          } else if (strcmp(token, "tan") == 0) {
            instruction -> opcode = TAN;
          } else if (strcmp(token, "cmp") == 0) {
            instruction -> opcode = COMPARE;
          } else if (strcmp(token, "floor") == 0) {
            instruction -> opcode = FLOOR;
          } else if (strcmp(token, "sqrt") == 0) {
            instruction -> opcode = SQUARE_ROOT;
          } else if (strcmp(token, "jmp") == 0) {
            instruction -> opcode = JUMP;
          } else if (strcmp(token, "jmpf") == 0) {
            instruction -> opcode = JUMP_IF_FALSE;
          } else if (strcmp(token, "jmpt") == 0) {
            instruction -> opcode = JUMP_IF_TRUE;
          } else if (strcmp(token, "jmpn") == 0) {
            instruction -> opcode = JUMP_IF_NEGATIVE;
          } else if (strcmp(token, "exit") == 0) {
            instruction -> opcode = EXIT;
          }
          tokens_count++;
        } else {
          if (strcmp(token, "_") == 0) {
            instruction -> ignored_variables[tokens_count - 1] = true;  
          } else {
            StackCell variable;
            bool success = parse_variable(vm, token, &variable);
            if (success) {
                instruction -> variables[tokens_count - 1] = variable;
            }
          }
          tokens_count++;
        }
      }
      start = i + 1;
    }
  }
}

void set_instruction(VM* vm, AssemblerInstruction* instructions, size_t index, const unsigned char* command) {
  for (int i = 0; i < 2; i++) {
    instructions[index].ignored_variables[i] = false;
    instructions[index].variables[i].type = POINTER;
    instructions[index].variables[i].value = (Variable) NULL;
  }
  parse_command(vm, command, &instructions[index]);
}

void exec_instructions(VM* vm, AssemblerInstruction* instructions, size_t instructions_count) {
  bool is_running = true;
  vm->ip = 0;
  while (is_running) {
      if (vm->ip >= instructions_count) {
        break;
      }
      AssemblerInstruction instruction = instructions[vm->ip++];
      // print_instruction(instruction);
      switch (instruction.opcode) {
        case EXIT:
          is_running = false;
          break;
        case SET_LOCAL:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          if (!instruction.ignored_variables[0] && instruction.ignored_variables[1]) {
            vm_reverse(vm, 2); 
          }
          vm_native_call(vm, SET_LOCAL, 2);
          break;
        case SET_GLOBAL:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          vm_native_call(vm, SET_GLOBAL, 2);
          break;
        case DEBUG:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, DEBUG, 1);
          break;
        case ADDITION:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          vm_native_call(vm, ADDITION, 2);
          break;
        case SUBTRACTION:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          vm_native_call(vm, SUBTRACTION, 2);
          break;
        case MULTIPLICATION:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          vm_native_call(vm, MULTIPLICATION, 2);
          break;
        case DIVISION:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          vm_native_call(vm, DIVISION, 2);
          break;
        case REMAINDER:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          vm_native_call(vm, REMAINDER, 2);
          break;
        case RADIANTS:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, RADIANTS, 1);
          break;
        case DEGREES:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, DEGREES, 1);
          break;
        case SIN:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, SIN, 1);
          break;
        case COS:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, COS, 1);
          break;
        case TAN:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, TAN, 1);
          break;
        case JUMP:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, JUMP, 1);
          break;
        case JUMP_IF_FALSE:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          if (!instruction.ignored_variables[0] && instruction.ignored_variables[1]) {
            vm_reverse(vm, 2); 
          }
          vm_native_call(vm, JUMP_IF_FALSE, 2);
          break;
        case JUMP_IF_TRUE:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          if (!instruction.ignored_variables[0] && instruction.ignored_variables[1]) {
            vm_reverse(vm, 2); 
          }
          vm_native_call(vm, JUMP_IF_TRUE, 2);
          break;
        case JUMP_IF_NEGATIVE:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          if (!instruction.ignored_variables[0] && instruction.ignored_variables[1]) {
            vm_reverse(vm, 2); 
          }
          vm_native_call(vm, JUMP_IF_NEGATIVE, 2);
          break;
        case COMPARE:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          if (!instruction.ignored_variables[1])
            vm_push(vm, instruction.variables[1]);
          if (!instruction.ignored_variables[0] && instruction.ignored_variables[1]) {
            vm_reverse(vm, 2); 
          }
          vm_native_call(vm, COMPARE, 2);
          break;
        case FLOOR:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, FLOOR, 1);
          break;
        case CEIL:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, CEIL, 1);
          break;
        case ROUND:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, ROUND, 1);
          break;
        case SQUARE_ROOT:
          if (!instruction.ignored_variables[0])
            vm_push(vm, instruction.variables[0]);
          vm_native_call(vm, SQUARE_ROOT, 1);
          break;
        default:
      }
    }
}

////////////////////////////////////////////////////////////

#endif
