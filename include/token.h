#ifndef TOKEN_DEFINITION
#define TOKEN_DEFINITION

#include "automaton.h"

typedef enum
{
    TokenProg,      // 0
    TokenStart,     // 1
    TokenRep,       // 2
    TokenID,        // 3
    // TokenLParen e TokenRParen comentados: a gramatica nao usa parenteses.
    // TokenLParen,
    // TokenRParen,
    TokenLBrack,    // 4
    TokenRBrack,    // 5
    // TokenComma comentado: a gramatica nao usa virgula.
    // TokenComma,
    TokenIf,        // 6
    TokenElse,      // 7
    TokenSens,      // 8
    TokenEnd,       // 9
    TokenInt,       // 10
    // TokenBinop e TokenUnop comentados: a gramatica nao define operadores.
    // TokenBinop,
    // TokenUnop,
    TokenMover,      // 11
    TokenDireita,    // 12
    TokenEsquerda,   // 13
    TokenLimpar,     // 14
    TokenVoltarBase, // 15
    TokenEOF,       // 16
    TokenSemicolon, // 17
    TokenIgn,       // 18
    TokenComment,   // 19
    TokenNULL       // 20
} TokenType;

typedef struct
{
    TokenType type;
    char *lexeme;
} Token;

TokenType lookup_token(const char *lexeme);

// Retorna o tipo de token que um caractere pode iniciar
TokenType infer_token_from_initial_char(const char initial_char);

void token_print(const Token *t);

void free_token(Token *token);
#endif

