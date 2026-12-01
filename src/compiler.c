#include "compiler.h"

void init_compiler(CompilerContext *ct, FILE *file_pointer)
{
    db_init(&ct->sc, file_pointer);
    ct->column = 0;
    ct->row = 0;
}

int init_compiler_from_path(CompilerContext *ct, const char *path)
{
    FILE *file_pointer = fopen(path, "r");
    if (!file_pointer)
        return 0;

    init_compiler(ct, file_pointer);
    return 1;
}