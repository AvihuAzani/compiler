#ifndef MACRO_H
#define MACRO_H
/*for all*/
#define ON 1
#define OFF 0
#define EMPTY 0
#define NO_INDEX_FOUND -1
#define DEFAULT_DATA 7
#define TRUE 1
#define FALSE 0
#define SIGN_DATA 'd'
#define SIGN_STRING 's'
#define SIGN_EXTERN 'e'
#define SIGN_ENTRY 'e'
#define SIGN_CODE 'c'
#define DONT_EDIT 'n'
#define EDIT 'y'
/*for code.h*/
#define ARE 3
#define METHOD 4
#define OPCODE 4
#define CONTENT 12
#define BINARY_LINE_SIZE (ARE+CONTENT)
#define MIN_WORDS_FROM_LINE 1
#define MID_WORDS_FROM_LINE 2
#define MAX_WORDS_FROM_LINE 3
#define INSTRUCTION_WORD 0
#define FIRST_WORD 1
#define SECOND_WORD 2
#define SOURCE_TO_ADDRESS 3
#define NOT_REGISTER 2
/*for op_code.h*/
#define NUM_OF_OPCODES 16
#define MAX_OPCODE_NAME 5
/*for symbol.h*/
#define NUM_OF_DIRECTIVE_WORDS 4
#define LENGTH_OF_LONGEST_WORD 8
#define MAX_LABEL_LENGTH 32
#define SPACE ' '
/*for symbol.h and pass.h*/
#define IC_START 100
#define MAX_LINE_LENGTH 82/*line is 80 chars+\n = 81 and in string it adds \0 in order to close it so 82 chars*/
#define TWO_OPERANDS 2
#define ONE_OPERAND 1
#define NO_OPERAND 0
#define INDIRECT_REGISTER_NUM_OF_CHARS 3
#define DIRECT_REGISTER_NUM_OF_CHARS 2
#define REGISTER_MAX_INDEX_CHAR '7'
#define REGISTER_MIN_INDEX_CHAR '0'
/*for main*/
#define OBJECT_FILE_ENDING ".ob"
#define ENTRY_FILE_ENDING ".ent"
#define EXTERN_FILE_ENDING ".ext"
#define READING_FILE_ENDING ".as"
#define NO_FILES 1
#endif
