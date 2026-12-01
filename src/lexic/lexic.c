#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lexic/lexic.h"
#include "lexic/token.h"
#include "lexic/automaton.h"

// Função que retorna o próximo token, consumindo parte da string
Token lexic_read_token(CompilerContext* ctx) {
    Token finalToken;
    StateType state = Start;                // Estado do autômato
    DoubleBuffer *source_code = &ctx->sc;

    char value = get_char(source_code);   // Valor do cursor

    // Estima token baseado no primeiro caractere
    TokenType tokenType = infer_token_from_initial_char(value);

    int tokenFound = 0;
    while (!tokenFound)
    {
        value = get_char(source_code);
        tokenFound = handle_state_transition(&state, value);

        if (tokenFound)
            break;
        advance(source_code);
    }

    int lexemeLenght = get_lexeme_lenght(source_code);
    if (state == Error)
    {
        char charOut[2];
        extract_lexeme(source_code, charOut);

        fprintf(stderr, "Lexic Error (l: %d, c: %d): Caracter not expected '%c'\n", 
            ctx->row + 1, ctx->column, charOut[0]);

        finalToken = (Token) {TokenNULL, ""};
    }
    else
    {
        if (state != StateEOF)
        {
            char *lexemeCopy = (char *)malloc((lexemeLenght + 1) * sizeof(char));
            if (lexemeCopy == NULL) {
                fprintf(stderr, "Erro de alocação de memória.\n");
                finalToken = (Token) {TokenNULL, ""};
            }
            else
            {

                extract_lexeme(source_code, lexemeCopy);
                // Determina se o token realmente é um ID ou uma palavra reservada
                if (tokenType == TokenID)
                    tokenType = lookup_token(lexemeCopy);

                // Correção de '!=' comentada junto com TokenUnop/TokenBinop (token.h).
                // else if (tokenType == TokenUnop && state == GenericBinop)
                //     tokenType = TokenBinop;

                finalToken = (Token) {tokenType, lexemeCopy};
            }

            // Atualiza número de linha e coluna
            if (tokenType == TokenIgn && lexemeCopy[0] == '\n')
            {
                ctx->row += 1;
                ctx->column = 0;
            }
        }
        else
        {
            finalToken = (Token) {tokenType, ""};
        }
    }

    ctx->column += lexemeLenght;
    return finalToken;
}

int lexic_analyze(CompilerContext *ctx)
{
    int success = 1;
    Token token;

    do
    {
        token = lexic_read_token(ctx);

        if (token.type == TokenNULL)
            success = 0;
        else
            token_print(&token);

        if (token.type != TokenEOF)
            free_token(&token);
    } while (token.type != TokenEOF);

    return success;
}