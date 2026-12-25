#include "tokens_tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../parser/lexeme/lexeme.h"
#include "../input/input.h"
#include <string.h>

//
//const char FIRST_PRECEDENCE[] = { '^', 'V' };
//const char SECOND_PRECEDENCE[] = { '*', '/' };
//const char THIRD_PRECEDENCE[] = { '+', '-' };
//
//const char* PRECEDENCES[] = { FIRST_PRECEDENCE, SECOND_PRECEDENCE, THIRD_PRECEDENCE };

int get_next_index(int curr_side_index, Tree_direction direction) {
	if (direction == Tree_direction_left)
		return curr_side_index - 1;
	if (direction == Tree_direction_right)
		return curr_side_index + 1;
}

bool check_is_at_end(int lexemes_length, int curr_side_index, Tree_direction direction) {
	if (direction == Tree_direction_left)
		return curr_side_index <= 0;
	if (direction == Tree_direction_right)
		return curr_side_index >= lexemes_length - 1;
}

bool is_already_seen(int curr_side_index, int* seen) {
	int curr_set = seen[curr_side_index];
	return curr_set == curr_side_index;
}

bool all_of_precedence_found(Operation_precedence precedence, int operators_by_precedence[]) {
	if (precedence == Operation_precedence_variable)
		return false;
	int curr = operators_by_precedence[precedence];
	if (curr <= 0)
		return true;
	return false;
}
bool is_closed(Lexeme* lexems, int lexemes_length, int index,
	Tree_direction direction, int* seen) {
	if (check_is_at_end(lexemes_length, index, direction))
		return true;

	int next = get_next_index(index, direction);

	return lexems[next].type == Lexeme_type_operation && seen[next];
}

int pow(int value, int power) {
	int acc = 1;
	for (int i = 0; i < power; i++)
		acc *= value;
	return acc;
}

int get_value(Token_tree* root, Token_tree* variables, int variables_lenght) {
	if (root->type == Lexeme_type_operation) {
		int left = get_value(root->left, variables, variables_lenght), right = get_value(root->right, variables, variables_lenght);

		switch (*root->value) {
		case '+':
			return left + right;
		case '-':
			return left - right;
		case '*':
			return left * right;
		case '/':
			return left / right;
		case '^':
			return pow(left, right);
		}
	}
	else if (root->type != Lexeme_type_operation) {
		if (root->type == Lexeme_type_variable) {
			for (int i = 0; i < variables_lenght; i++) {
				Token_tree token_variable = variables[i];
				if (token_variable.index == root->index)
					return atoi(token_variable.value);
			}
		}

		return atoi(root->value);
	}
}

int print_values(Token_tree* root) {
	if (root->left)
		print_values(root->left);

	printf("%s", root->value);

	if (root->right)
		print_values(root->right);
}


int append_variables(Token_tree*** buffer, Token_tree* token, int* curr_index, int* capacity) {
	if (*curr_index >= *capacity) {
		*capacity *= 2;
		Token_tree* temp = realloc(*buffer, *capacity);
		if (!temp)
			return -1;

		*buffer = temp;
	}

	(*buffer)[*curr_index] = token;
	*curr_index += 1;
	return 0;
}

void get_variables(Token_tree* root, int* curr_index, Token_tree*** variables, int* cap) {
	if (root->type == Lexeme_type_variable) {
		append_variables(variables, root, curr_index, cap);
		return;
	}
	if (root->left)
		get_variables(root->left, curr_index, variables, cap);
	if (root->right)
		get_variables(root->right, curr_index, variables, cap);
}

int resolve_values(Token_tree* root) {
	int cap = 12;
	int index = 0;
	Token_tree** variables = malloc(cap * sizeof(Token_tree));
	get_variables(root, &index, &variables, &cap);

	for (int i = 0; i < index; i++) {
		int length = 0;
		size_t size = 0;

		printf("Digite um valor para a variável %s: ", variables[i]->value);
		char* input = read_line_with_size(stdin, &length, &size);
		char* value = malloc(length + 1);
		memcpy(value, input, length + 1);
		value[length] = '\0';
		variables[i]->value = value;
	}
	printf("Todos os valores adicionados\n");
	print_values(root);
	printf("\n");
	return get_value(root, variables, index);
}

Token_tree* fill_children(
	Token_tree* root,
	Lexeme* lexems,
	int lexemes_length,
	int curr_side_index,
	Tree_direction direction,
	int* seen,
	int operators_by_precedence[],
	Operation_precedence curr_precedence,
	bool get_child) {


	Token_tree* curr = calloc(1, sizeof * curr);

	curr->parent = root;
	curr->side = direction;
	curr->type = lexems[curr_side_index].type;
	curr->value = lexems[curr_side_index].name;
	curr->index = lexems[curr_side_index].index;
	curr->precedence = lexems[curr_side_index].precedence;

	int next_index = get_next_index(curr_side_index, direction);
	bool is_at_end = check_is_at_end(lexemes_length, curr_side_index, direction);

	if (all_of_precedence_found(curr_precedence, operators_by_precedence)) {
		curr_precedence += 1;
	}

	if (curr->type == Lexeme_type_operation && curr->precedence == curr_precedence) {
		int next_right = get_next_index(curr_side_index, Tree_direction_right);
		int next_left = get_next_index(curr_side_index, Tree_direction_left);

		operators_by_precedence[curr_precedence] -= 1;

		seen[curr_side_index] = 1;
		curr->left = fill_children(curr, lexems, lexemes_length, next_left, Tree_direction_left, seen, operators_by_precedence, curr_precedence, true);
		curr->right = fill_children(curr, lexems, lexemes_length, next_right, Tree_direction_right, seen, operators_by_precedence, curr_precedence, true);

		return curr;
	}
	else if (curr->type != Lexeme_type_operation &&
		is_closed(lexems, lexemes_length, curr_side_index, Tree_direction_left, seen) &&
		is_closed(lexems, lexemes_length, curr_side_index, Tree_direction_right, seen))
	{
		seen[curr_side_index] = 1;
		return curr;
	}

	return fill_children(root, lexems, lexemes_length, get_next_index(curr_side_index, direction), direction, seen, operators_by_precedence, curr_precedence, false);
}


Token_tree* get_root(Lexeme* lexems, int lexemes_length, int* root_index_res) {
	int root_index = 0;
	int min_index = lexemes_length;
	Operation_precedence current_greater_precedence = Operation_precedence_pow_or_root;

	for (int i = 0; i < lexemes_length; i++) {
		Lexeme curr = lexems[i];

		if (curr.type == Lexeme_type_operation && curr.precedence < current_greater_precedence) {
			root_index = i;
			current_greater_precedence = curr.precedence;
		}
	}

	Lexeme root_lex = lexems[root_index];
	Token_tree* token_root = calloc(1, sizeof * token_root);
	token_root->parent = NULL;
	token_root->value = root_lex.name;
	token_root->type = root_lex.type;
	token_root->precedence = root_lex.precedence;
	token_root->index = root_lex.index;
	token_root->resolve_values = resolve_values;
	*root_index_res = root_index;
	return token_root;
}

Token_tree* mount_tree(Lexeme* lexems, int lexemes_length) {
	int root_index = 0;
	Token_tree* root = get_root(lexems, lexemes_length, &root_index);
	int* seen = calloc(lexemes_length, sizeof * seen);
	seen[root_index] = 1;
	int operators_by_precedence[4] = { 0,0,0,0 };
	for (int i = 0; i < lexemes_length; i++)
		operators_by_precedence[lexems[i].precedence] += 1;
	operators_by_precedence[root->precedence] -= 1;


	root->left = fill_children(root, lexems, lexemes_length, get_next_index(root_index, Tree_direction_left), Tree_direction_left, seen, operators_by_precedence, root->precedence, false);
	root->right = fill_children(root, lexems, lexemes_length, get_next_index(root_index, Tree_direction_right), Tree_direction_right, seen, operators_by_precedence, root->precedence, false);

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