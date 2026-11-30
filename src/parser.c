#include "include/parser.h"
#include "include/lexic/lexic.h"
#include "include/lexic/token.h"

// Entrypoint
// Função que chama repetidamente o analizado léxico para ler o próximo token
void parser_parse(CompilerContext *ctx) {
    Token t;
    do  {
        t = lexic_read_token(ctx);
        if (t.type != TokenEOF) {
            if (t.type != TokenNULL) 
                token_print(&t);
            free_token(&t);
        }
    } while (t.type != TokenEOF);
}
