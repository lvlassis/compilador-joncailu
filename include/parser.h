#ifndef PARSER_H
#define PARSER_H

#define NUM_STATES 61
#define STACK_SIZE 1024

#include "compiler.h"
#include "lexic/token.h"

#include <stdio.h>
#include <stdlib.h>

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

typedef enum {
    AST_PROGRAM, // program
    AST_LITERAL, // Números, IDs, etc
    AST_CMD, // mover, direita, esquerda, limpar, voltar_base
    AST_IF, // if, else
    AST_REPEAT, // repeat
    AST_SENSOR, // sujo, obstaculo
    AST_BLOCK, // block
    AST_IRRELEVANT // ';', '{', '}', 'inicio', 'fim'...
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
    TokenType ttype;
    TokenType nttype;
    char* str; // Lexema dos IDs
    int rep; // Número de repetições em repeat n <block>
    struct ASTNode *block; // Bloco principal de if ou repeat
    struct ASTNode *condition;
    struct ASTNode *else_block; // Bloco para else | NULL se não houver
    struct ASTNode *next; // Permite encadeamento de comandos ao invés de ter um tipo específico para lista
} ASTNode;

extern const Production rules[];
extern const int gotoTable[NUM_STATES][NUM_NON_TERMINALS];
extern const Action actionTable[NUM_STATES][NUM_TERMINALS];

// Função de parsing
// Recebe o contexto do compilador (arquivo source) e iniciará o processo de parsing do código-fonte, construindo a árvore de sintaxe abstrata (AST) e verificando a conformidade com a gramática da linguagem.
int parser_parse(CompilerContext* ctx, ASTNode* rootNode, int lexical, int syntactic, int debug);
ASTNodeType getNodeTypeFromTerminals(Token token);
ASTNodeType getNodeTypeFromNTerminals(Token token);
ASTNode *copyASTNode(ASTNode *original);
void initNode(ASTNode *node);
const char* getASTTypeName(ASTNodeType type);
void printNode(ASTNode *node, int depth, const char *label);

#endif
