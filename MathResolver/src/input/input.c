#include <stdio.h>
#include "input.h"
#include <stdlib.h>

char* read_line(FILE* fp) {
	size_t capacity = 12, length = 0;
	char* buffer = malloc(capacity);
	if (!buffer)
		return NULL;

	int current_char;
	while ((current_char = fgetc(fp)) != EOF && current_char != '\n') {
		if (length + 1 >= capacity) {
			capacity *= 2;
			char* tempBuffer = realloc(buffer, capacity);
			if (!tempBuffer) {
				free(buffer);
				return NULL;
			}
			buffer = tempBuffer;
		}
		buffer[length++] = current_char;
	}

	if (current_char == EOF && length == 0) {
		free(buffer);
		return NULL;
	}
	buffer[length] = '\0';
	char* temp = NULL;
	realloc(temp, length);
	if (temp)
		buffer = temp;
	return buffer;
}

char* read_line_with_size(FILE* fp, int* returned_length, size_t* size) {
	size_t capacity = 12, length = 0;
	char* buffer = malloc(capacity);
	if (!buffer)
		return NULL;

	int current_char;
	while ((current_char = fgetc(fp)) != EOF && current_char != '\n') {
		if (length + 1 >= capacity) {
			capacity *= 2;
			char* tempBuffer = realloc(buffer, capacity);
			if (!tempBuffer) {
				free(buffer);
				return NULL;
			}
			buffer = tempBuffer;
		}
		buffer[length++] = current_char;
	}

	if (current_char == EOF && length == 0) {
		free(buffer);
		return NULL;
	}
	buffer[length] = '\0';
	char* temp = NULL;
	realloc(temp, length + 1);
	if (temp)
		buffer = temp;
	*returned_length = length;
	*size = (length + 1) * sizeof(char);
	return buffer;
}