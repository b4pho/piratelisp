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
  STRING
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
  size_t lp; // locals pointer
  size_t gp; // globals pointer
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
  char* value;
  switch (cell.type) {
    case INTEGER:
      type = "INTEGER";
      sprintf(value, "%" PRId64, cell.value);
      break;
    case FLOATING:
      type = "FLOATING";
      sprintf(value, "%lf", cell.value);
      break;
    default:
      type = "UNKNOWN (yet!)";
      value = "N/A";
  }
  printf("%s - %s", type, value);
}

VM* vm_new() {
  VM* vm = malloc(sizeof(VM));
  vm->sp = 0;
  vm->fp = 0;
  vm->lp = 0;
  vm->gp = 0;
  return vm;
}

typedef int (*Function)(VM *vm, int arg_count);

void vm_push(VM* vm, StackCell cell) {
  vm->stack[vm->fp + 256 + vm->sp++] = cell;
}

StackCell vm_pop(VM* vm) {
  return vm->stack[vm->fp + 256 + --(vm->sp)];
}

uint8_t vm_set_local(VM* vm, StackCell cell) {
  vm->stack[vm->fp + vm->lp++] = cell;
  return vm->lp - 1;
}

size_t vm_set_global(VM* vm, StackCell cell) {
  vm->globals[vm->gp++] = cell;
  return vm->gp - 1;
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
  StackCell var = vm_pop(vm);
  StackCell var2 = vm_pop(vm);
  if (var.type != var2.type) {
    return -2;
  }
  switch (var.type) {
    case INTEGER:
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
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  uint8_t index = vm_set_local(vm, var);
  StackCell var2; vm_new_cell(INTEGER, (Variable) (int64_t) index, &var2);
  vm_push(vm, var2);
  return 1;
}

int fn_setg(VM* vm, int argc) {
  if (argc != 1) {
    return -1;
  }
  StackCell var = vm_pop(vm);
  size_t index = vm_set_global(vm, var);
  StackCell var2; vm_new_cell(INTEGER, (Variable) (int64_t) index, &var2);
  vm_push(vm, var2);
  return 1;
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

typedef enum {
  GLOBAL,
  LOCAL,
  STACK
} AssemblerOutputType;

typedef struct {
  AssemblerOutputType type;
  size_t index;
} AssemblerOutput;

typedef struct {
  Opcode opcode;
  AssemblerOutput output;
  StackCell variables[2];
} AssemblerInstruction;

VariableType variable_type_from_prefix(unsigned char ch) {
  VariableType type;
  switch (ch) {
    case '!':
      type = INTEGER;
      break;
    case '#':
      type = FLOATING;
      break;
    case '$':
      type = STRING;
      break;
    case 'b':
      type = BOOLEAN;
      break;
    default:
      type = POINTER;
  }
  return type;
}

void parse_value(const unsigned char* variable, StackCell* cell) {
  int result;
  printf("XXX: %s\n", variable);
  int64_t data_i;
  result = sscanf(variable, "%" PRId64, &data_i);
  if (result == 1) {
    cell->value.integer = data_i;
    return;
  }

  double data_f;
  result = sscanf(variable, "%lf", &data_f);
  if (result == 1) {
    cell->value.floating = data_f;
    return;
  }
  printf("result %d\n", result);
}

void parse_variable(VM* vm, const unsigned char* variable, StackCell* cell) {
  char type_char, scope_char;
  unsigned int index;
  printf(">>> <%s>\n", variable);
  int result = sscanf(variable, "%c%c:%x", &type_char, &scope_char, &index);
  if (result == 3) {
    cell->type = variable_type_from_prefix(type_char);
    switch (scope_char) {
      case 'l':
        cell->value = vm->stack[vm->fp + index].value;
        break;
      case 'g':
        cell->value = vm->globals[index].value;
        break;
      default:
        // error?
    }
    print_variable(*cell);
  } else {
    parse_value(variable, cell);
  }
}

void parse_command(VM* vm, const unsigned char* command, AssemblerInstruction* instruction) {
  int tokens_count = 0;
  for (size_t i = 0, start = 0; i <= strlen(command); i++) {
    if (command[i] == ' ' || command[i] == '\t' || command[i] == '\n' || command[i] == '\r' || command[i] == '\0') {
      if (i-start > 0) {
        unsigned char token[256] = {0};
        sprintf(token, "%.*s", i-start, command + start);
        printf("token: %s %d\n", token, tokens_count);
        if (tokens_count == 0) {
          if (strcmp(token, "set-local") == 0) {
            instruction -> opcode = SET_LOCAL;
          }
          tokens_count++;
        } else {
          StackCell variable;
          parse_variable(vm, token, &variable);
          printf("%s > \n", token);

          tokens_count++;
          //instruction->variables[tokens_count - 2].type
          // TODO: add var type and value... somehow parse the string perhaps?
          //instruction -> variables[tokens_count - 1].type = varType;
          //instruction -> variables[tokens_count - 1].value = varValue;
        }
      }
      start = i + 1;
    }
  }
}

void exec_command(VM* vm, const unsigned char* command) {
  AssemblerInstruction instruction;
  parse_command(vm, command, &instruction);
  switch (instruction.opcode) {
    case SET_LOCAL:
      break;
    default:
  }
}

////////////////////////////////////////////////////////////

#endif
