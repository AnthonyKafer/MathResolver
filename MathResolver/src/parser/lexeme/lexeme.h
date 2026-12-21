#ifndef LEXEME_H
#define LEXEME_H
#include <stddef.h>

typedef enum Lexeme_type {
	Lexeme_type_variable = 0,
	Lexeme_type_operation = 1,
	Lexeme_type_number = 2
} Lexeme_type;

typedef struct Lexeme {
	char* name;
	int index;
	Lexeme_type type;
} Lexeme;

#endif