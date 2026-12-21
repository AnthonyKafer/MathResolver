#include "src/parser/lexeme/lexeme.h"
#include "parser.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

bool compare(char c, Lexeme_type type) {
	switch (type) {
	case Lexeme_type_variable: return isalpha(c);
	case Lexeme_type_operation: return ispunct(c);
	case Lexeme_type_number: return isalnum(c);
	}
}

Lexeme peek_lexeme(int* index, char* input, size_t* tokens_list_index, Lexeme_type type) {
	int start = *index;
	int end = start;

	while (compare(input[end], type)) {
		end++;
	}
	int lex_name_length = (end - start);

	char* lex_number_value = malloc(lex_name_length + 1);
	memcpy(lex_number_value, input + start, lex_name_length + 1);

	lex_number_value[lex_name_length] = '\0';

	Lexeme new_lex = {
		.name = lex_number_value,
		.index = (int)*tokens_list_index,
		.type = type
	};

	*index = end;

	return new_lex;
}

int append_lexeme(Lexeme** buffer, Lexeme* new_lex, int* tokens_list_index, int* capacity) {
	int next_size = (*tokens_list_index + 1) * sizeof(Lexeme);
	if (next_size > *capacity) {
		*capacity *= 2;
		Lexeme* temp = realloc(*buffer, *capacity);
		if (!temp)
			return -1;

		*buffer = temp;
	}

	(*buffer)[*tokens_list_index] = *new_lex;
	*tokens_list_index += 1;
	return 0;
}

Lexeme* parse_to_lexemes(char* input, int* total_lexems, size_t input_length) {
	size_t capacity = sizeof(Lexeme) * 4, tokens_list_index = 0;
	Lexeme* tokens_buffer = malloc(capacity);

	size_t i = 0;
	char current_char;

	while (i < input_length && (current_char = input[i]) != '\0') {
		Lexeme lex;

		if (isspace(current_char)) {
			i++;
			continue;
		}

		else if (isdigit(current_char)) {
			lex = peek_lexeme(&i, input, &tokens_list_index, Lexeme_type_number);
		}
		else if (isalpha(current_char)) {
			lex = peek_lexeme(&i, input, &tokens_list_index, Lexeme_type_variable);
		}
		else if (ispunct(current_char)) {
			lex = peek_lexeme(&i, input, &tokens_list_index, Lexeme_type_operation);
		}
		if (lex.name)
			append_lexeme(&tokens_buffer, &lex, &tokens_list_index, &capacity);

	}
	*total_lexems = tokens_list_index;
	return tokens_buffer;
}

char* lexeme_type_name(Lexeme_type t) {
	switch (t) {
	case Lexeme_type_variable:  return "variable";
	case Lexeme_type_operation: return "operation";
	case Lexeme_type_number:    return "number";
	}
}