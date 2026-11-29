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
    TokenLParen,    // 4
    TokenRParen,    // 5
    TokenLBrack,    // 6
    TokenRBrack,    // 7
    TokenComma,     // 8
    TokenIf,        // 9
    TokenElse,      // 10
    TokenSens,      // 11
    TokenEnd,       // 12
    TokenInt,       // 13
    TokenBinop,     // 14
    TokenUnop,      // 15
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

