#include "include/compiler.h"

void init_compiler(CompilerContext *ct, FILE *file_pointer)
{
    db_init(&ct->sc, file_pointer);
    ct->column = 0;
    ct->row = 0;
}