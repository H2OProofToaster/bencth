//
// Created by nick on 7/2/26.
//

#ifndef BENCTH_STRING_H
#define BENCTH_STRING_H

#include "../lexer.h"
#include "allocator.h"

void b_lexemeToLiteral(Token* t);
size_t b_strlen(const char* data);
int b_strcmp(const char* a, const char* b);
char* b_intToString(Arena* a, int i);
char* b_concat(Arena* a, const char* b, const char* c);
char* b_concatArray(Arena* a, const int num, const char** chars);

#endif //BENCTH_STRING_H