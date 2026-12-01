#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexic/token.h"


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
        // case '(':
        //     tokenType = TokenLParen;
        //     break;
        // case ')':
        //     tokenType = TokenRParen;
        //     break;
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
        // case '!':
        //     tokenType = TokenUnop;
        //     break;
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
                tokenType = TokenInt;
            else 
                tokenType = TokenNULL;
    }
    return tokenType;
}

void token_print(const Token *t)
{   
    if (t->type == TokenEOF)
    {
        printf("TokenType: %s | Lexema: [EOF]\n", getTokenName(t->type));
        return;
    }

    switch (t->lexeme[0])
    {
        case ' ':
            printf("TokenType: %s | Lexema: [' ']\n", getTokenName(t->type));
            break;
        case '\t':
            printf("TokenType: %s | Lexema: ['\\t']\n", getTokenName(t->type));
            break;
        case '\n':
            printf("TokenType: %s | Lexema: ['\\n']\n", getTokenName(t->type));
            break;
        case ((char) EOF):

        default:
            printf("TokenNumber: %s | Lexema: [%s]\n", getTokenName(t->type), t->lexeme);
    }
}

const char* getTokenName(TokenType t) {
    switch (t) {
        case TokenProg:       return "TokenProg";
        case TokenStart:      return "TokenStart";
        case TokenRep:        return "TokenRep";
        case TokenID:         return "TokenID";
        case TokenLBrack:     return "TokenLBrack";
        case TokenRBrack:     return "TokenRBrack";
        case TokenIf:         return "TokenIf";
        case TokenElse:       return "TokenElse";
        case TokenSensSujo:   return "TokenSensSujo";
        case TokenSensObs:    return "TokenSensObs";
        case TokenEnd:        return "TokenEnd";
        case TokenInt:        return "TokenInt";
        case TokenEOF:        return "TokenEOF";
        case TokenSemicolon:  return "TokenSemicolon";
        case TokenMover:      return "TokenMover";
        case TokenDireita:    return "TokenDireita";
        case TokenEsquerda:   return "TokenEsquerda";
        case TokenLimpar:     return "TokenLimpar";
        case TokenVoltarBase: return "TokenVoltarBase";
        case TokenNULL:       return NULL;
        default:              return "TokenUnknown";
    }
}

const char* getNonTerminalName(NonTerminal nt) {
    switch (nt) {
        case NT_PreProgram:  return "NT_PreProgram";
        case NT_Program:     return "NT_Program";
        case NT_CommandList: return "NT_CommandList";
        case NT_Command:     return "NT_Command";
        case NT_Block:       return "NT_Block";
        case NT_Sensor:      return "NT_Sensor";
        case NT_Null:        return NULL;
        default:             return "NT_Unknown";
    }
}

void free_token (Token *token)
{
    if (token->type != TokenNULL)
        free(token->lexeme);
}