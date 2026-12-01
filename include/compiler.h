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

// Abre o arquivo em 'path' e inicializa o contexto a partir dele.
// Retorna 1 em caso de sucesso, 0 caso o arquivo nao possa ser aberto.
int init_compiler_from_path(CompilerContext *ct, const char *path);

#endif // COMPILER_H
