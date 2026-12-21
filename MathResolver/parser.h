#include "src/parser/lexeme/lexeme.h"

#pragma once
Lexeme* parse_to_lexemes(char* input, int* total_lexems, size_t input_length);
char* lexeme_type_name(Lexeme_type t);