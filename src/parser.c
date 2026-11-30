#include "parser.h"
#include "lexic/lexic.h"
#include "lexic/token.h"

// Função que chama repetidamente o analizado léxico para ler o próximo token
int parser_parse(CompilerContext *ctx) {
    Token t;
    Action action;
    Production prod;

    int stack[1024];
    int sp = 0;
    stack[sp] = 0;

    do  {
        t = lexic_read_token(ctx);
        if (t.type == TokenNULL || t.type == TokenIgn)
            continue;
        action = actionTable[stack[sp]][t.type];
        printf("Action: t[%d] v[%d] | \n", action.type, action.value);


        if (t.type != TokenEOF) {
            if (t.type != TokenNULL) 
                token_print(&t);
            free_token(&t);
        }

        switch (action.type)
        {
            case ACT_SHIFT:
                stack[++sp] = action.value;
                //printf("stack: %d at sp %d\n", stack[sp], sp);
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
        printf("Stack: ");
        for(int i = 0; i <= sp; i++)
        {
            printf("| %d ", stack[i]);
        }
        printf("\n\n");
    } while (t.type != TokenEOF);
    return 1;
}

const Production rules[8] = {
    [0] = {NT_PreProgram,  1}, // Regra 0
    [1] = {NT_Program,     5}, // Regra 1
    [2] = {NT_CommandList, 2}, // Regra 2
    [3] = {NT_Command,     2}, // Regra 3 - 7
    [4] = {NT_Command,     3}, // Regra 8
    [5] = {NT_Command,     5}, // Regra 9
    [6] = {NT_Sensor,      1}, // Regra 10-11
    [7] = {NT_Block,       3}  // Regra 12
};

const int gotoTable[NUM_STATES][NUM_NON_TERMINALS] = 
{
    [0][NT_Program] = 1,
    [4][NT_CommandList] = 5, 
    [4][NT_Command] = 7, 
    [7][NT_CommandList] = 8, 
    [7][NT_Command] = 7, 
    [20][NT_Block] = 21, 
    [22][NT_CommandList] = 25, 
    [22][NT_Command] = 23, 
    [23][NT_CommandList] = 24, 
    [23][NT_Command] = 23, 
    [27][NT_Sensor] = 28, 
    [28][NT_Block] = 29, 
    [30][NT_Block] = 31, 
    [32][NT_CommandList] = 33, 
    [32][NT_Command] = 23
};

const Action actionTable[NUM_STATES][NUM_TERMINALS] = 
{
    [0][TokenProg] = {ACT_SHIFT, 2}, 
    [1][TokenEOF] = {ACT_ACCEPT, 999}, 
    [2][TokenID] = {ACT_SHIFT, 3}, 
    [3][TokenStart] = {ACT_SHIFT, 4}, 
    [4][TokenMover] = {ACT_SHIFT, 9}, 
    [4][TokenDireita] = {ACT_SHIFT, 11}, 
    [4][TokenEsquerda] = {ACT_SHIFT, 13}, 
    [4][TokenLimpar] = {ACT_SHIFT, 15}, 
    [4][TokenVoltarBase] = {ACT_SHIFT, 17}, 
    [4][TokenRep] = {ACT_SHIFT, 19}, 
    [4][TokenIf] = {ACT_SHIFT, 27}, 
    [5][TokenEnd] = {ACT_SHIFT, 6}, 
    [6][TokenEOF] = {ACT_REDUCE, 1}, 
    [7][TokenMover] = {ACT_SHIFT, 9}, 
    [7][TokenDireita] = {ACT_SHIFT, 11}, 
    [7][TokenEsquerda] = {ACT_SHIFT, 13}, 
    [7][TokenEsquerda] = {ACT_SHIFT, 15}, 
    [7][TokenVoltarBase] = {ACT_SHIFT, 17}, 
    [7][TokenRep] = {ACT_SHIFT, 19}, 
    [7][TokenIf] = {ACT_SHIFT, 27}, 
    [8][TokenEnd]         = {ACT_REDUCE, 2},
    [9][TokenSemicolon] = {ACT_SHIFT, 10}, 
    [10][TokenMover]      = {ACT_REDUCE, 3},
    [10][TokenDireita]    = {ACT_REDUCE, 3},
    [10][TokenEsquerda]   = {ACT_REDUCE, 3},
    [10][TokenLimpar]     = {ACT_REDUCE, 3},
    [10][TokenVoltarBase] = {ACT_REDUCE, 3},
    [10][TokenRep]        = {ACT_REDUCE, 3},
    [10][TokenIf]         = {ACT_REDUCE, 3},
    [11][TokenSemicolon] = {ACT_SHIFT, 12}, 
    [12][TokenMover]      = {ACT_REDUCE, 3},
    [12][TokenDireita]    = {ACT_REDUCE, 3},
    [12][TokenEsquerda]   = {ACT_REDUCE, 3},
    [12][TokenLimpar]     = {ACT_REDUCE, 3},
    [12][TokenVoltarBase] = {ACT_REDUCE, 3},
    [12][TokenRep]        = {ACT_REDUCE, 3},
    [12][TokenIf]         = {ACT_REDUCE, 3},
    [13][TokenSemicolon] = {ACT_SHIFT, 14}, 
    [14][TokenMover]      = {ACT_REDUCE, 3},
    [14][TokenDireita]    = {ACT_REDUCE, 3},
    [14][TokenEsquerda]   = {ACT_REDUCE, 3},
    [14][TokenLimpar]     = {ACT_REDUCE, 3},
    [14][TokenVoltarBase] = {ACT_REDUCE, 3},
    [14][TokenRep]        = {ACT_REDUCE, 3},
    [14][TokenIf]         = {ACT_REDUCE, 3},
    [15][TokenSemicolon] = {ACT_SHIFT, 16}, 
    [16][TokenMover]      = {ACT_REDUCE, 3},
    [16][TokenDireita]    = {ACT_REDUCE, 3},
    [16][TokenEsquerda]   = {ACT_REDUCE, 3},
    [16][TokenLimpar]     = {ACT_REDUCE, 3},
    [16][TokenVoltarBase] = {ACT_REDUCE, 3},
    [16][TokenRep]        = {ACT_REDUCE, 3},
    [16][TokenIf]         = {ACT_REDUCE, 3}, 
    [17][TokenSemicolon] = {ACT_SHIFT, 18}, 
    [18][TokenMover]      = {ACT_REDUCE, 3},
    [18][TokenDireita]    = {ACT_REDUCE, 3},
    [18][TokenEsquerda]   = {ACT_REDUCE, 3},
    [18][TokenLimpar]     = {ACT_REDUCE, 3},
    [18][TokenVoltarBase] = {ACT_REDUCE, 3},
    [18][TokenRep]        = {ACT_REDUCE, 3},
    [18][TokenIf]         = {ACT_REDUCE, 3}, 
    [19][TokenInt] = {ACT_SHIFT, 20}, 
    [20][TokenLBrack] = {ACT_SHIFT, 22}, 
    [21][TokenMover]      = {ACT_REDUCE, 4},
    [21][TokenDireita]    = {ACT_REDUCE, 4},
    [21][TokenEsquerda]   = {ACT_REDUCE, 4},
    [21][TokenLimpar]     = {ACT_REDUCE, 4},
    [21][TokenVoltarBase] = {ACT_REDUCE, 4},
    [21][TokenRep]        = {ACT_REDUCE, 4},
    [21][TokenIf]         = {ACT_REDUCE, 4},
    [22][TokenMover] = {ACT_SHIFT, 9}, 
    [22][TokenDireita] = {ACT_SHIFT, 11}, 
    [22][TokenEsquerda] = {ACT_SHIFT, 13}, 
    [22][TokenLimpar] = {ACT_SHIFT, 15}, 
    [22][TokenVoltarBase] = {ACT_SHIFT, 17}, 
    [22][TokenRep] = {ACT_SHIFT, 19}, 
    [22][TokenIf] = {ACT_SHIFT, 27}, 
    [23][TokenMover] = {ACT_SHIFT, 9}, 
    [23][TokenMover] = {ACT_SHIFT, 11}, 
    [23][TokenEsquerda] = {ACT_SHIFT, 13}, 
    [23][TokenLimpar] = {ACT_SHIFT, 15}, 
    [23][TokenVoltarBase] = {ACT_SHIFT, 17}, 
    [23][TokenRep] = {ACT_SHIFT, 19}, 
    [23][TokenIf] = {ACT_SHIFT, 27}, 
    [24][TokenRBrack]     = {ACT_REDUCE, 2},
    [25][TokenRBrack] = {ACT_SHIFT, 26}, 
    [26][TokenMover]      = {ACT_REDUCE, 7},
    [26][TokenDireita]    = {ACT_REDUCE, 7},
    [26][TokenEsquerda]   = {ACT_REDUCE, 7},
    [26][TokenLimpar]     = {ACT_REDUCE, 7},
    [26][TokenVoltarBase] = {ACT_REDUCE, 7},
    [26][TokenRep]        = {ACT_REDUCE, 7},
    [26][TokenIf]         = {ACT_REDUCE, 7}, 
    [27][TokenSensSujo] = {ACT_SHIFT, 35}, 
    [27][TokenSensObs] = {ACT_SHIFT, 36}, 
    [28][TokenLBrack] = {ACT_SHIFT, 32}, 
    [29][TokenElse] = {ACT_SHIFT, 30}, 
    [29][TokenMover]      = {ACT_REDUCE, 4},
    [29][TokenDireita]    = {ACT_REDUCE, 4},
    [29][TokenEsquerda]   = {ACT_REDUCE, 4},
    [29][TokenLimpar]     = {ACT_REDUCE, 4},
    [29][TokenVoltarBase] = {ACT_REDUCE, 4},
    [29][TokenRep]        = {ACT_REDUCE, 4},
    [29][TokenIf]         = {ACT_REDUCE, 4}, 
    [30][TokenLBrack] = {ACT_SHIFT, 22}, 
    [31][TokenMover]      = {ACT_REDUCE, 5},
    [31][TokenDireita]    = {ACT_REDUCE, 5},
    [31][TokenEsquerda]   = {ACT_REDUCE, 5},
    [31][TokenLimpar]     = {ACT_REDUCE, 5},
    [31][TokenVoltarBase] = {ACT_REDUCE, 5},
    [31][TokenRep]        = {ACT_REDUCE, 5},
    [31][TokenIf]         = {ACT_REDUCE, 5},
    [32][TokenMover] = {ACT_SHIFT, 9}, 
    [32][TokenDireita] = {ACT_SHIFT, 11}, 
    [32][TokenEsquerda] = {ACT_SHIFT, 13}, 
    [32][TokenLimpar] = {ACT_SHIFT, 15}, 
    [32][TokenVoltarBase] = {ACT_SHIFT, 17}, 
    [32][TokenRep] = {ACT_SHIFT, 19}, 
    [32][TokenIf] = {ACT_SHIFT, 27}, 
    [33][TokenRBrack] = {ACT_SHIFT, 34}, 
    [34][TokenMover]      = {ACT_REDUCE, 7},
    [34][TokenDireita]    = {ACT_REDUCE, 7},
    [34][TokenEsquerda]   = {ACT_REDUCE, 7},
    [34][TokenLimpar]     = {ACT_REDUCE, 7},
    [34][TokenVoltarBase] = {ACT_REDUCE, 7},
    [34][TokenRep]        = {ACT_REDUCE, 7},
    [34][TokenIf]         = {ACT_REDUCE, 7},
    [34][TokenElse]       = {ACT_REDUCE, 7}, 
    [35][TokenLBrack]     = {ACT_REDUCE, 6},
    [36][TokenLBrack]     = {ACT_REDUCE, 6},
};
