#include "include/parser.h"
#include "include/lexic.h"
#include "include/token.h"

// Entrypoint
// Função que chama repetidamente o analizado léxico para ler o próximo token
void parser_parse(CompilerContext *ctx) {
    Token t;
    Action action;
    Production prod;

    int stack[1024];
    int sp = 0;
    stack[sp] = 0;

    do  {
        t = lexic_read_token(ctx);
        action = actionTable[stack[sp]][t.type];

        switch (action.type)
        {
            case ACT_SHIFT:
                stack[++sp] = action.value;
                break;
            case ACT_REDUCE:
                prod = rules[action.value];
                sp -= prod.rtn;
                stack[sp] = gotoTable[stack[sp]][prod.nt];
                break;
            case ACT_ACCEPT:
                return 0;
            case ACT_ERROR:
                printf("Tem erro aí, mano!");
        }
        if (t.type != TokenEOF) {
            if (t.type != TokenNULL) 
                token_print(&t);
            free_token(&t);
        }
    } while (t.type != TokenEOF);
}
