#include "stack.h"
#include <stdlib.h>
#include "../parser/lexeme/lexeme.h"
const size_t DEFAULT_STACK_CAP = 12;

stack_ptr push(Stack* self, Lexeme* lexeme) {
	if ((size_t)self->count == self->capacity) {
		size_t new_cap = self->capacity * 2;
		Lexeme* temp = realloc(self->lexemes, new_cap * sizeof * temp);
		if (!temp)
			return self;
		self->lexemes = temp;
		self->capacity = new_cap;
	}
	self->lexemes[self->count++] = *lexeme;
	return self;
}

Lexeme pop(Stack* self) {
	if (self->count <= 0)
		return (Lexeme) { 0 };

	return self->lexemes[--self->count];
}

Stack* init_stack() {
	Stack* st = calloc(1, sizeof(Stack));
	st->count = 0;
	st->capacity = DEFAULT_STACK_CAP;
	st->lexemes = calloc(DEFAULT_STACK_CAP, sizeof * st->lexemes);
	st->push = push;
	st->pop = pop;
	return st;
}
