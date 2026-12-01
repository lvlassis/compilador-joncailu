#ifndef TOKEN_DEFINITION
#define TOKEN_DEFINITION

#include <stddef.h>

typedef enum 
{
    TokenProg,      // 0
    TokenStart,     // 1
    TokenRep,       // 2
    TokenID,        // 3
    //TokenLParen,    // 4
    //TokenRParen,    // 5
    TokenLBrack,    // 6
    TokenRBrack,    // 7
    //TokenComma,     // 8
    TokenIf,        // 9
    TokenElse,      // 10
    TokenSensSujo,  // 11
    TokenSensObs,   // 12
    TokenEnd,       // 13
    TokenInt,       // 14
    TokenEOF,       // 17
    TokenSemicolon, // 18
    TokenIgn,       // 19
    TokenComment,   // 20
    TokenMover,     // 22
    TokenDireita,   // 23
    TokenEsquerda,  // 24
    TokenLimpar,    // 25
    TokenVoltarBase,// 26
    NUM_TERMINALS,   // 28
    TokenNULL      // 27
} TokenType;

typedef enum {
    NT_PreProgram,
    NT_Program,
    NT_CommandList,
    NT_Command,
    NT_Block,
    NT_Sensor,
    NUM_NON_TERMINALS,
    NT_Null
} NonTerminal;


typedef struct
{
    TokenType type;
    char *lexeme;
} Token;

typedef Token Keyword;

static const Keyword KEYWORDS[] = {
    {TokenDireita, "direita"},
    {TokenEsquerda, "esquerda"},
    {TokenEnd, "fim"},
    {TokenStart, "inicio"},
    {TokenLimpar, "limpar"},
    {TokenMover, "mover"},
    {TokenSensObs, "obstaculo"},
    {TokenProg, "programa"},
    {TokenRep, "repetir"},
    {TokenIf, "se"},
    {TokenElse, "senao"},
    {TokenSensSujo, "sujo"},
    {TokenVoltarBase, "voltar_base"}
};

static const size_t NUM_KEYWORDS = sizeof(KEYWORDS) / sizeof(KEYWORDS[0]);

TokenType lookup_token(const char *lexeme);

// Retorna o tipo de token que um caractere pode iniciar
TokenType infer_token_from_initial_char(const char initial_char);
void token_print(const Token *t);
void free_token(Token *token);
const char* getTokenName(TokenType t);
const char* getNonTerminalName(NonTerminal nt);
#endif

