#include "../parser/lexeme/lexeme.h"

#pragma once

typedef enum Tree_direction {
	Tree_direction_left = 0,
	Tree_direction_right = 1,
	Tree_direction_root = -1
} Tree_direction;
typedef struct Token_tree Token_tree, * token;

typedef struct Token_tree {
	struct Token_tree* parent;
	struct Token_tree* left;
	struct Token_tree* right;

	Lexeme_type type;
	Tree_direction side;
	char* value;
	int index;
	Operation_precedence precedence;
	int(*resolve_values)(Token_tree* root);
} Token_tree;

Token_tree* mount_tree(Lexeme* lexems, int lexemes_length);
void print_tree(Token_tree* root);
int resolve_values(Token_tree* root);