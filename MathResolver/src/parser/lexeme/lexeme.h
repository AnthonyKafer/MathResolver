#pragma once
typedef enum Operation_precedence {
	Operation_precedence_variable = 3,
	Operation_precedence_pow_or_root = 2,
	Operation_precedence_mult_or_div = 1,
	Operation_precedence_add_or_sub = 0,
} Operation_precedence;

typedef enum Lexeme_type {
	Lexeme_type_variable = 0,
	Lexeme_type_operation = 1,
	Lexeme_type_number = 2
} Lexeme_type;

typedef struct Lexeme {
	char* name;
	int index;
	Lexeme_type type;
	Operation_precedence precedence;
} Lexeme;
