#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "include/token.h"


TokenType lookup_token(const char *lexeme)
{
    switch (lexeme[0])
    {
        case 'p':
            if (strcmp(lexeme, "programa") == 0) return TokenProg;
            break;
        case 'i':
            if (strcmp(lexeme, "inicio") == 0) return TokenStart;
            break;
        case 'r':
            if (strcmp(lexeme, "repetir") == 0) return TokenRep;
            break;
        case 's':
            if (strcmp(lexeme, "se") == 0) return TokenIf;
            if (strcmp(lexeme, "senao") == 0) return TokenElse;
            if (strcmp(lexeme, "sujo") == 0) return TokenSens;
            break;
        case 'o':
            if (strcmp(lexeme, "obstaculo") == 0) return TokenSens;
            break;
        case 'f':
            if (strcmp(lexeme, "fim") == 0) return TokenEnd;
            break;
        case 'm':
            if (strcmp(lexeme, "mover") == 0) return TokenMover;
            break;
        case 'd':
            if (strcmp(lexeme, "direita") == 0) return TokenDireita;
            break;
        case 'e':
            if (strcmp(lexeme, "esquerda") == 0) return TokenEsquerda;
            break;
        case 'l':
            if (strcmp(lexeme, "limpar") == 0) return TokenLimpar;
            break;
        case 'v':
            if (strcmp(lexeme, "voltar_base") == 0) return TokenVoltarBase;
            break;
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