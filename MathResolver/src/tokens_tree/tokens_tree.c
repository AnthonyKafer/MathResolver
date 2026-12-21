#include "tokens_tree.h"
#include <stdlib.h>
#include <stdio.h>

int get_next_index(int curr_side_index, Tree_direction direction) {
	if (direction == Tree_direction_left)
		return curr_side_index - 1;
	if (direction == Tree_direction_right)
		return curr_side_index + 1;
}

int check_is_at_end(int lexemes_length, int curr_side_index, Tree_direction direction) {
	if (direction == Tree_direction_left)
		return curr_side_index <= 0;
	if (direction == Tree_direction_right)
		return curr_side_index >= lexemes_length;
}

Token_tree* fill_children(Token_tree* root, Lexeme* lexems, int lexemes_length, int curr_side_index, Tree_direction direction) {
	Token_tree* curr = calloc(1, sizeof * curr);

	curr->parent = root;
	curr->side = direction;
	curr->type = lexems[curr_side_index].type;
	curr->value = lexems[curr_side_index].name;

	if (curr->type == Lexeme_type_number || curr->type == Lexeme_type_variable)
		return curr;

	int next_right = get_next_index(curr_side_index, Tree_direction_right);
	int next_left = get_next_index(curr_side_index, Tree_direction_left);

	curr->left = fill_children(curr, lexems, lexemes_length, next_left, Tree_direction_left);
	curr->right = fill_children(curr, lexems, lexemes_length, next_right, Tree_direction_right);

	return curr;
}

Token_tree* get_root(Lexeme* lexems, int lexemes_length, int* root_index_res) {
	int root_index = 0;

	for (int i = 0; i < lexemes_length; i++) {
		Lexeme curr = lexems[i];

		if (curr.type == Lexeme_type_operation) {
			root_index = i;
		}
	}
	Lexeme root_lex = lexems[root_index];
	Token_tree* token_root = calloc(1, sizeof * token_root);
	token_root->parent = NULL;
	token_root->value = root_lex.name;
	token_root->type = root_lex.type;

	*root_index_res = root_index;
	return token_root;
}

Token_tree* mount_tree(Lexeme* lexems, int lexemes_length) {
	int root_index = 0;
	Token_tree* root = get_root(lexems, lexemes_length, &root_index);

	root->left = fill_children(root, lexems, lexemes_length, get_next_index(root_index, Tree_direction_left), Tree_direction_left);
	root->right = fill_children(root, lexems, lexemes_length, get_next_index(root_index, Tree_direction_right), Tree_direction_right);

	return root;
}

void print_tree(Token_tree* root) {
	printf("token: %s ", root->value);
	if (root->parent)
		printf("é filho de: %s", root->parent->value);
	printf("\n");

	if (root->left)
		print_tree(root->left);
	if (root->right)
		print_tree(root->right);
}

int resolve_value(Token_tree* node) {
	return 1;
}

