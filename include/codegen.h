#ifndef CODEGEN
#define CODEGEN

#include "parser.h"

const char* get_python_func(TokenType t);
void generate_python(ASTNode *node, FILE *out, int indent);
#endif