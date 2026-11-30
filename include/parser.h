#ifndef PARSER_H
#define PARSER_H

#define NUM_STATES 38

#include "compiler.h"
#include "lexic/token.h"

#include <stdio.h>

// Função de parsing
// Recebe o contexto do compilador (arquivo source) e iniciará o processo de parsing do código-fonte, construindo a árvore de sintaxe abstrata (AST) e verificando a conformidade com a gramática da linguagem.
int parser_parse(CompilerContext* ctx);

typedef enum {
    ACT_ERROR = 0,
    ACT_ACCEPT,
    ACT_SHIFT,
    ACT_REDUCE
} ActionType;

typedef struct {
    ActionType type;
    int value;
} Action;

typedef struct {
    NonTerminal nt; // Não terminal à esquerda da produção
    int rtn; // Número de tokens no lado direito da produção
} Production;

extern const Production rules[8];
extern const int gotoTable[NUM_STATES][NUM_NON_TERMINALS];
extern const Action actionTable[NUM_STATES][NUM_TERMINALS];

#endif // PARSER_H
