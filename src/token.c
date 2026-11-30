#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "include/token.h"


static int compare_keywords(const void *word, const void *element)
{
    const char *searched_word = (const char *) word;
    const Keyword *kw = (const Keyword*) element;
    return strcmp(searched_word, kw->lexeme);
}

TokenType lookup_token(const char *lexeme)
{
    Keyword *match = bsearch(
        lexeme,
        KEYWORDS,
        NUM_KEYWORDS,
        sizeof(Keyword),
        compare_keywords
    );

    if (match != NULL)
    {
        return match->type;
    }

    return TokenID;
}

TokenType infer_token_from_initial_char(const char initial_char)
{
    TokenType tokenType;
    switch (initial_char) {
        case '\0':
        case EOF:
            tokenType = TokenEOF;
            break;
        case '{':
            tokenType = TokenLBrack;
            break;
        case '}':
            tokenType = TokenRBrack;
            break;
        case ';':
            tokenType = TokenSemicolon;
            break;
        // TokenLParen e TokenRParen comentados: a gramatica nao usa parenteses.
        // case '(':
        //     tokenType = TokenLParen;
        //     break;
        // case ')':
        //     tokenType = TokenRParen;
        //     break;
        // TokenBinop comentado: a gramatica nao define operadores binarios.
        // case '+':
        // case '-':
        // case '/':
        // case '\%':
        // case '>':
        // case '<':
        // case '|':
        // case '&':
        // case '=':
        //     tokenType = TokenBinop;
        //     break;
        // TokenUnop comentado: a gramatica nao define operador unario.
        // case '!':
        //     tokenType = TokenUnop;
        //     break;
        // TokenComma comentado: a gramatica nao usa virgula.
        // case ',':
        //     tokenType = TokenComma;
        //     break;
        case '\n':
        case ' ':
        case '\t':
            tokenType = TokenIgn;
            break;
        case '#':
            tokenType = TokenComment;
            break;
        default:
            if (isalpha(initial_char) || initial_char == '_')
                tokenType = TokenID;
            else if (isdigit(initial_char)) 
                tokenType = TokenID;
            else 
                tokenType = TokenNULL;
    }
    return tokenType;
}

void token_print(const Token *t)
{   
    switch (t->lexeme[0])
    {
        case ' ':
            printf("Lexema: [' '] | TokenNumber: %d\n", t->type);
            break;
        case '\t':
            printf("Lexema: ['\\t'] | TokenNumber: %d\n", t->type);
            break;
        case '\n':
            printf("Lexema: ['\\n'] | TokenNumber: %d\n", t->type);
            break;
        default:
            printf("Lexema: [%s] | TokenNumber: %d\n", t->lexeme, t->type);
    }
}

void free_token (Token *token)
{
    if (token->type != TokenNULL)
        free(token->lexeme);
}