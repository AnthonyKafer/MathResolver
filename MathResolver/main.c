#include <stdio.h>
#include <windows.h>
#include <stdbool.h>
#include "src/input/input.h"
#include "src/parser/lexeme/lexeme.h"
#include "src/parser/parser.h"
#include "src/tokens_tree/tokens_tree.h"
#include "src/stack/stack.h"

void print_stack(Stack* st) {
	printf("Count: %d\n", st->count);
	printf("Capacity: %d\n", st->capacity);

	for (int i = 0; i < st->count; i++) {
		printf("Token: %s\n", st->lexemes[i].name);
		printf("Index: %d\n\n", st->lexemes[i].index);
	}

}

void main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	while (true) {
		printf("Escreva uma expressão: \n");
		int length = 0;
		size_t size = 0;
		char* line = read_line_with_size(stdin, &length, &size);
		system("cls");
		int total_lexems = 0;
		Lexeme* lexemes = parse_to_lexemes(line, &total_lexems, length);

		for (int i = 0; i < total_lexems; i++) {
			Lexeme curr = lexemes[i];
			printf("Token name: %s\n", curr.name);
			printf("Índice: %d\n", curr.index);
			printf("Tipo: %s\n\n", lexeme_type_name(curr.type));
		}
		Token_tree* root = mount_tree(lexemes, total_lexems);

		print_tree(root);

		int value = root->resolve_values(root);
		printf("Resultado: \033[0;32m%d\033[0m\n", value);
		free(lexemes);
	}

	//Stack* stack = init_stack();

	//Lexeme* teste1 = calloc(1, sizeof(Lexeme));
	//teste1->name = "1\0";
	//teste1->index = 1;

	//Lexeme* teste2 = calloc(1, sizeof(Lexeme));
	//teste2->name = "2\0";
	//teste2->index = 2;

	//Lexeme* teste3 = calloc(1, sizeof(Lexeme));
	//teste3->name = "3\0";
	//teste3->index = 3;


	//stack->push(stack, teste1);
	//stack->push(stack, teste2);
	//print_stack(stack);
	//printf("----------------------------------------------------------------------------\n");
	//Lexeme poped = stack->pop(stack);
	//printf("Poped Token: %s\n", poped.name);
	//printf("Poped Index: %d\n\n", poped.index);
	//printf("----------------------------------------------------------------------------\n");
	//stack->push(stack, teste3);
	//print_stack(stack);

}

