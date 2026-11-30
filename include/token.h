#ifndef TOKEN_DEFINITION
#define TOKEN_DEFINITION

#include <stddef.h>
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
    TokenEOF,       // 11
    TokenSemicolon, // 12
    TokenIgn,       // 13
    TokenComment,   // 14
    TokenNULL       // 15
} TokenType;

typedef struct
{
    TokenType type;
    char *lexeme;
} Token;

typedef Token Keyword;

static const Keyword KEYWORDS[] = {
    {TokenEnd, "fim"},
    {TokenStart, "inicio"},
    {TokenSens, "obstaculo"},
    {TokenProg, "programa"},
    {TokenRep, "repetir"},
    {TokenIf, "se"},
    {TokenElse, "senao"},
    {TokenSens, "sujo"}
};

static const size_t NUM_KEYWORDS = sizeof(KEYWORDS) / sizeof(KEYWORDS[0]);

TokenType lookup_token(const char *lexeme);

// Retorna o tipo de token que um caractere pode iniciar
TokenType infer_token_from_initial_char(const char initial_char);

void token_print(const Token *t);

void free_token(Token *token);
#endif

