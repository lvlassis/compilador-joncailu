#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "include/lexic.h"
#include "include/token.h"
#include "include/automaton.h"

// Função que retorna o próximo token, consumindo parte da string
Token lexic_read_token(CompilerContext* ctx) {
    Token finalToken;
    StateType state = Start;                // Estado do autômato
    DoubleBuffer *source_code = &ctx->sc;

    char value = get_char(source_code);   // Valor do cursor

    // Estima token baseado no primeiro caractere
    // A única imprecisão é quando este é '!'
    // Neste caso, o token inicialmente é tido como 'TokenUnop'
    // Mas caso haja um '=' logo em seguida, a classificação correta é 'TokenBinop'
    // Isso é corrigido com o auxílio do estado terminal após a finalização do autômato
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
            ctx->row, ctx->column, charOut[0]);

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
                
                // Corrige a estimativa inicial, caso o lexema seja um '!='
                // Por conta do token inicial, o token estimado é 'TokenUnop'
                // quando na realidade é 'TokenBinop'
                else if (tokenType == TokenUnop && state == GenericBinop)
                    tokenType = TokenBinop;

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
            finalToken = (Token) {tokenType, (char*) EOF};
        }
    }

    ctx->column += lexemeLenght;
    return finalToken;
}