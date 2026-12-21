#include <stdio.h>
#include <windows.h>
#include <stdbool.h>
#include "src/input/input.h"
#include "src/parser/lexeme/lexeme.h"
#include "src/parser/parser.h"
#include "src/tokens_tree/tokens_tree.h"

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

		//for (int i = 0; i < total_lexems; i++) {
		//	Lexeme curr = lexemes[i];
			//printf("Token name: %s\n", curr.name);
			//printf("Índice: %d\n", curr.index);
			//printf("Tipo: %s\n\n", lexeme_type_name(curr.type));
		//}
		Token_tree* root = mount_tree(lexemes, total_lexems);
		print_tree(root);
		free(lexemes);
	}

}