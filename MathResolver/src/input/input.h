#pragma once
#include <stdio.h>

char* read_line(FILE* fp);
char* read_line_with_size(FILE* fp, int* returned_length, size_t* size);