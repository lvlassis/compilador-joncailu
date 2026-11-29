#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "include/lexic.h"
#include "include/token.h"
#include "include/automaton.h"

// Função que retorna o próximo token, consumindo parte da string
Token lexic_read_token(CompilerContext* ctx) {
    int cursor = ctx->current_pos;          // Posição do cursor na string
    int auxCursor = cursor;
    char value = ctx->source_code[cursor];   // Valor do cursor

    StateType state = Start;                // Estado do autômato
    TokenType tokenType = TokenNULL;

    Token finalToken;

    int tokenFound = 0;
    for (int i = 0; !tokenFound; i++)
    {
        auxCursor = cursor + i;
        value = ctx->source_code[auxCursor];

        tokenFound = handle_state_transition(&state, value);
    }

    if (state == Error)
    {
        fprintf(stderr, "Lexic Error on line : \n");
        finalToken = (Token) {TokenNULL, ""};
    }
    else
    {
        char *charCopy = (char *)malloc((auxCursor + 1) * sizeof(char));
        if (charCopy == NULL) {
            fprintf(stderr, "Erro de alocação de memória.\n");
            finalToken = (Token) {TokenNULL, ""};
        }
        else
        {
            strncpy(charCopy, ctx->source_code, auxCursor);
            charCopy[auxCursor] = '\0';

            if (tokenType == TokenID)
                tokenType = lookup_token(charCopy);

            finalToken = (Token) {tokenType, charCopy};
        }
    }

    ctx->source_code += auxCursor;
    return finalToken;
}
