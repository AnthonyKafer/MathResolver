#include "../parser/lexeme/lexeme.h"
#pragma once

typedef struct Stack Stack, * stack_ptr;

typedef struct Stack {
	Lexeme* lexemes;
	int count;
	size_t capacity;

	stack_ptr(*push)(Stack*, Lexeme* lexeme);
	Lexeme(*pop)(Stack*);
} Stack;

Stack* init_stack();
Lexeme pop(Stack* self);
stack_ptr push(Stack* self, Lexeme* lexeme);