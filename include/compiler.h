#ifndef COMPILER_H
#define COMPILER_H

#include "lexic/double_buffer.h"
#include <stdio.h>

// Contexto do Compilador
// Local para colocar variáveis globais para os componentes conversarem entre sí
typedef struct {
    DoubleBuffer sc; // Double Buffers with source Code 
    int row;
    int column;
} CompilerContext;

void init_compiler(CompilerContext *ct, FILE *file_pointer);

#endif // COMPILER_H
