#include "parser.h"
#include "lexic/lexic.h"
#include "lexic/token.h"

// Função que chama repetidamente o analizado léxico para ler o próximo token
int parser_parse(CompilerContext *ctx, ASTNode *rootNode, int lexical, int syntactic, int debug) {
    int sucess_code = 0; // Sucess

    Token t;
    Action action;
    Production prod;

    int stack[STACK_SIZE];
    ASTNode ASTStack[STACK_SIZE];
    int sp = 0;
    stack[sp] = 0;

    int reducing = 0;
    do  {
        if (reducing)
        {
            reducing = 0;

            action = actionTable[stack[sp]][t.type];
            if (debug) 
            {
                printf("Action: t[%d] v[%d] | \n", action.type, action.value);
                if (t.type != TokenNULL) 
                    token_print(&t);
            }
        }
        else 
        {
            t = lexic_read_token(ctx);

            // No caso de haver um único erro léxico, o código objeto não deve ser gerado
            if (t.type == TokenNULL)
            {
                sucess_code = 1;
                continue;
            }

            // Não leva em conta comentários, quebras de linha, espaços, etc
            if (t.type == TokenIgn || t.type == TokenComment)
                continue;

            // Não permite finalização com sucesso no caso de haver erros léxicos
            if (t.type == TokenEOF && sucess_code)
                return 1;

            if (lexical && !debug && t.type != TokenNULL) 
                token_print(&t);
        }
        action = actionTable[stack[sp]][t.type];

        if (debug) 
        {
            printf("Action: t[%d] v[%d] | \n", action.type, action.value);
            if (t.type != TokenNULL) 
                token_print(&t);
        }
        
        ASTNode node;
        initNode(&node);
        switch (action.type)
        {
            case ACT_REDUCE:
                prod = rules[action.value];
                node.type = getNodeTypeFromNTerminals((Token){prod.nt, ""});
                node.nttype = prod.nt;

                switch (node.type)
                    {
                        case AST_PROGRAM:
                            node.block = copyASTNode(&ASTStack[--sp]); // Ignora FIM, pega Lista de comandos
                            sp -= 4; // Ignora INICIO, ID e PROGRAMA
                            break;
                        case AST_SENSOR:
                            node.ttype = ASTStack[sp--].ttype; // Ignora sujo/obstáculo
                            break;
                        case AST_BLOCK:
                            node.block = copyASTNode(&ASTStack[--sp]); // Ignora } e pega Lista de comandos
                            sp-=2; // Ignora {}
                            break;
                        case AST_CMD:
                            switch (action.value) // Tratamento diferente dependendo da regra
                            {
                                case 2:
                                    node.next = copyASTNode(&ASTStack[sp--]);
                                    node.block = copyASTNode(&ASTStack[sp--]);
                                    break;
                                case 3:
                                    node.ttype = ASTStack[sp - 1].ttype;
                                    sp -= 2;
                                    break;
                                case 4:
                                    node.block = copyASTNode(&ASTStack[sp--]); // Pega bloco e diminui
                                    if (ASTStack[sp].type == AST_LITERAL) // Lida com o loop de repetição
                                    {
                                        node.rep = ASTStack[sp--].rep; // Pera variável de controle e vai para REPETIR
                                        sp--; // Ignora REPETIR
                                    }
                                    else // Lida com SE sem ELSE
                                    {
                                        node.condition = copyASTNode(&ASTStack[sp--]);
                                        sp--;
                                    }
                                    break;
                                case 5:
                                    node.else_block = copyASTNode(&ASTStack[sp--]);
                                    sp--;
                                    node.block = copyASTNode(&ASTStack[sp--]);
                                    node.condition = copyASTNode(&ASTStack[sp--]);
                                    sp--;
                                    break;
                                case 8:
                                    // Não diminui nenhum estado
                                    node.type = AST_IRRELEVANT;
                                    break;
                            }
                    }

                stack[++sp] = gotoTable[stack[sp]][prod.nt];
                ASTStack[sp] = node;
                reducing = 1;
                break;
            case ACT_SHIFT:
                stack[sp+1] = action.value;

                node.ttype = t.type;
                node.type = getNodeTypeFromTerminals(t);
                if (node.ttype == TokenInt)
                    node.rep = atoi(t.lexeme);

                ASTStack[++sp] = node;
                break;
            case ACT_ACCEPT:
                if (syntactic || debug)
                {
                    printf("\n");
                    printNode(&ASTStack[1], 0, "Root");
                }
                *rootNode = ASTStack[1];
                return 0;
            case ACT_ERROR:
                fprintf(stderr, "Syntax Error (l: %d, c: %d): Unexpected token [%s | %s]\n", 
                    ctx->row+1, ctx->column - strlen(t.lexeme), getTokenName(t.type), t.lexeme);
                return 1;
        }

        if (debug) 
        {
            printf("Stack: ");
            for(int i = 0; i <= sp; i++)
            {
                printf("| %d ", stack[i]);
            }
            printf("\n\n");
        }

        if (action.type != ACT_REDUCE && action.type != ACT_ACCEPT)
            free_token(&t);
    } while (action.type != ACT_ERROR);
    return 1;
}


void initNode(ASTNode *node)
{
    node->type = AST_IRRELEVANT;
    node->ttype = TokenNULL;
    node->nttype = NT_Null;
    node->str = NULL;
    node->rep = 0;
    node->block = NULL;
    node->condition = NULL;
    node->else_block = NULL;
    node->next = NULL;
}

ASTNode *copyASTNode(ASTNode *original)
{
    if (original == NULL) return NULL;

    ASTNode *newNode = malloc(sizeof(ASTNode));
    if (newNode == NULL) return NULL;

    newNode->type = original->type;
    newNode->ttype = original->ttype;
    newNode->nttype = original->nttype;
    newNode->str = original->str;
    newNode->rep = original->rep;
    newNode->block = original->block;
    newNode->condition = original->condition;
    newNode->else_block = original->else_block;
    newNode->next = original->next;

    return newNode;
}

ASTNodeType getNodeTypeFromTerminals(Token token)
{
    switch (token.type)
    {
        case TokenProg:
            return AST_PROGRAM;
        case TokenRep:
            return AST_REPEAT;
        case TokenID:
        case TokenInt:
            return AST_LITERAL;
        case TokenIf:
        case TokenElse:
            return AST_IF;
        case TokenSensSujo:
        case TokenSensObs:
            return AST_SENSOR;
        case TokenMover:
        case TokenDireita:
        case TokenEsquerda:
        case TokenLimpar:
        case TokenVoltarBase:
            return AST_CMD;
        case TokenStart:
        case TokenLBrack:
        case TokenRBrack:
        case TokenEnd:
        case TokenEOF:
        case TokenSemicolon:
            return AST_IRRELEVANT;
    }
}

ASTNodeType getNodeTypeFromNTerminals(Token token)
{
    switch (token.type)
    {   
        case NT_PreProgram:
        case NT_Program:
            return AST_PROGRAM;
        case NT_CommandList:
        case NT_Command:
            return AST_CMD;
        case NT_Block:
            return AST_BLOCK;
        case NT_Sensor:
            return AST_SENSOR;
    }
}

const char* getASTTypeName(ASTNodeType type) {
    switch (type) {
        case AST_PROGRAM:    return "PROGRAM";
        case AST_REPEAT:     return "REPEAT";
        case AST_CMD:        return "CMD";
        case AST_LITERAL:    return "LITERAL";
        case AST_IF:         return "IF";
        case AST_BLOCK:      return "BLOCK";
        case AST_SENSOR:     return "SENSOR";
        case AST_IRRELEVANT: return "EMPTY/IRRELEVANT";
        default:             return "UNKNOWN";
    }
}


void printNode(ASTNode *node, int depth, const char *label) {
    if (node == NULL) return;

    for (int i = 0; i < depth; i++) {
        printf("    ");
    }
    if (depth > 0) {
        printf("└── ");
    }

    if (label != NULL) {
        printf("%s: ", label);
    }

    printf("[%s", getASTTypeName(node->type));

    const char *ntName = getNonTerminalName(node->nttype);
    if (ntName != NULL) {
        printf(" | nt: %s", ntName);
    }

    const char *tokName = getTokenName(node->ttype);
    if (tokName != NULL) {
        printf(" | op: '%s'", tokName);
    }
    if (node->str != NULL) {
        printf(" | id: '%s'", node->str);
    }
    if (node->rep > 0) {
        printf(" | rep: %d", node->rep);
    }
    printf("]\n");

    if (node->condition != NULL)
        printNode(node->condition, depth + 1, "Condition");

    if (node->block != NULL)
        printNode(node->block, depth + 1, "Block");

    if (node->else_block != NULL)
        printNode(node->else_block, depth + 1, "Else");

    if (node->next != NULL)
        printNode(node->next, depth + 1, "Next");
}

const Production rules[] = {
    [0] = {NT_PreProgram,  1}, // Regra 0
    [1] = {NT_Program,     5}, // Regra 1
    [2] = {NT_CommandList, 2}, // Regra 2
    [3] = {NT_Command,     2}, // Regra 3 - 7
    [4] = {NT_Command,     3}, // Regra 8
    [5] = {NT_Command,     5}, // Regra 9
    [6] = {NT_Sensor,      1}, // Regra 10-11
    [7] = {NT_Block,       3}, // Regra 12
    [8] = {NT_CommandList, 0}
};

const int gotoTable[NUM_STATES][NUM_NON_TERMINALS] = {
    [0][NT_Program] = 1,
    [4][NT_CommandList] = 5,   [4][NT_Command] = 7,
    [7][NT_CommandList] = 8,   [7][NT_Command] = 7,
    [20][NT_Block] = 21,
    [22][NT_CommandList] = 25, [22][NT_Command] = 23,
    [23][NT_CommandList] = 24, [23][NT_Command] = 23,
    [27][NT_Sensor] = 28,
    [28][NT_Block] = 29,
    [30][NT_Block] = 31,
    [32][NT_CommandList] = 33, [32][NT_Command] = 23,
    [48][NT_Block] = 50,
    [49][NT_CommandList] = 56, [49][NT_Command] = 23,
    [51][NT_Sensor] = 52,
    [52][NT_Block] = 53,
    [54][NT_Block] = 55,
    [58][NT_CommandList] = 59, [58][NT_Command] = 23
};

const Action actionTable[NUM_STATES][NUM_TERMINALS] = {
    [0][TokenProg] = {ACT_SHIFT, 2},
    [1][TokenEOF] = {ACT_ACCEPT, 0},
    [2][TokenID] = {ACT_SHIFT, 3},
    [3][TokenStart] = {ACT_SHIFT, 4},

    [4][TokenMover] = {ACT_SHIFT, 9},
    [4][TokenDireita] = {ACT_SHIFT, 11},
    [4][TokenEsquerda] = {ACT_SHIFT, 13},
    [4][TokenLimpar] = {ACT_SHIFT, 15},
    [4][TokenVoltarBase] = {ACT_SHIFT, 17},
    [4][TokenRep] = {ACT_SHIFT, 19},
    [4][TokenIf] = {ACT_SHIFT, 27},
    [4][TokenEnd] = {ACT_REDUCE, 8},

    [5][TokenEnd] = {ACT_SHIFT, 6},
    [6][TokenEOF] = {ACT_REDUCE, 1},

    [7][TokenMover] = {ACT_SHIFT, 9},
    [7][TokenDireita] = {ACT_SHIFT, 11},
    [7][TokenEsquerda] = {ACT_SHIFT, 13},
    [7][TokenLimpar] = {ACT_SHIFT, 15},
    [7][TokenVoltarBase] = {ACT_SHIFT, 17},
    [7][TokenRep] = {ACT_SHIFT, 19},
    [7][TokenIf] = {ACT_SHIFT, 27},
    [7][TokenEnd] = {ACT_REDUCE, 8},

    [8][TokenEnd] = {ACT_REDUCE, 2},

    [9][TokenSemicolon] = {ACT_SHIFT, 10},
    [10][TokenEnd] = {ACT_REDUCE, 3},
    [10][TokenMover] = {ACT_REDUCE, 3},
    [10][TokenDireita] = {ACT_REDUCE, 3},
    [10][TokenEsquerda] = {ACT_REDUCE, 3},
    [10][TokenLimpar] = {ACT_REDUCE, 3},
    [10][TokenVoltarBase] = {ACT_REDUCE, 3},
    [10][TokenRep] = {ACT_REDUCE, 3},
    [10][TokenIf] = {ACT_REDUCE, 3},

    [11][TokenSemicolon] = {ACT_SHIFT, 12},
    [12][TokenEnd] = {ACT_REDUCE, 3},
    [12][TokenMover] = {ACT_REDUCE, 3},
    [12][TokenDireita] = {ACT_REDUCE, 3},
    [12][TokenEsquerda] = {ACT_REDUCE, 3},
    [12][TokenLimpar] = {ACT_REDUCE, 3},
    [12][TokenVoltarBase] = {ACT_REDUCE, 3},
    [12][TokenRep] = {ACT_REDUCE, 3},
    [12][TokenIf] = {ACT_REDUCE, 3},

    [13][TokenSemicolon] = {ACT_SHIFT, 14},
    [14][TokenEnd] = {ACT_REDUCE, 3},
    [14][TokenMover] = {ACT_REDUCE, 3},
    [14][TokenDireita] = {ACT_REDUCE, 3},
    [14][TokenEsquerda] = {ACT_REDUCE, 3},
    [14][TokenLimpar] = {ACT_REDUCE, 3},
    [14][TokenVoltarBase] = {ACT_REDUCE, 3},
    [14][TokenRep] = {ACT_REDUCE, 3},
    [14][TokenIf] = {ACT_REDUCE, 3},

    [15][TokenSemicolon] = {ACT_SHIFT, 16},
    [16][TokenEnd] = {ACT_REDUCE, 3},
    [16][TokenMover] = {ACT_REDUCE, 3},
    [16][TokenDireita] = {ACT_REDUCE, 3},
    [16][TokenEsquerda] = {ACT_REDUCE, 3},
    [16][TokenLimpar] = {ACT_REDUCE, 3},
    [16][TokenVoltarBase] = {ACT_REDUCE, 3},
    [16][TokenRep] = {ACT_REDUCE, 3},
    [16][TokenIf] = {ACT_REDUCE, 3},

    [17][TokenSemicolon] = {ACT_SHIFT, 18},
    [18][TokenEnd] = {ACT_REDUCE, 3},
    [18][TokenMover] = {ACT_REDUCE, 3},
    [18][TokenDireita] = {ACT_REDUCE, 3},
    [18][TokenEsquerda] = {ACT_REDUCE, 3},
    [18][TokenLimpar] = {ACT_REDUCE, 3},
    [18][TokenVoltarBase] = {ACT_REDUCE, 3},
    [18][TokenRep] = {ACT_REDUCE, 3},
    [18][TokenIf] = {ACT_REDUCE, 3},

    [19][TokenInt] = {ACT_SHIFT, 20},
    [20][TokenLBrack] = {ACT_SHIFT, 22},

    [21][TokenEnd] = {ACT_REDUCE, 4},
    [21][TokenMover] = {ACT_REDUCE, 4},
    [21][TokenDireita] = {ACT_REDUCE, 4},
    [21][TokenEsquerda] = {ACT_REDUCE, 4},
    [21][TokenLimpar] = {ACT_REDUCE, 4},
    [21][TokenVoltarBase] = {ACT_REDUCE, 4},
    [21][TokenRep] = {ACT_REDUCE, 4},
    [21][TokenIf] = {ACT_REDUCE, 4},

    [22][TokenMover] = {ACT_SHIFT, 37},
    [22][TokenDireita] = {ACT_SHIFT, 39},
    [22][TokenEsquerda] = {ACT_SHIFT, 41},
    [22][TokenLimpar] = {ACT_SHIFT, 43},
    [22][TokenVoltarBase] = {ACT_SHIFT, 45},
    [22][TokenRep] = {ACT_SHIFT, 47},
    [22][TokenIf] = {ACT_SHIFT, 51},
    [22][TokenRBrack] = {ACT_REDUCE, 8},

    [23][TokenMover] = {ACT_SHIFT, 37},
    [23][TokenDireita] = {ACT_SHIFT, 39},
    [23][TokenEsquerda] = {ACT_SHIFT, 41},
    [23][TokenLimpar] = {ACT_SHIFT, 43},
    [23][TokenVoltarBase] = {ACT_SHIFT, 45},
    [23][TokenRep] = {ACT_SHIFT, 47},
    [23][TokenIf] = {ACT_SHIFT, 51},
    [23][TokenRBrack] = {ACT_REDUCE, 8},

    [24][TokenRBrack] = {ACT_REDUCE, 2},
    [25][TokenRBrack] = {ACT_SHIFT, 26},

    [26][TokenEnd] = {ACT_REDUCE, 7},
    [26][TokenMover] = {ACT_REDUCE, 7},
    [26][TokenDireita] = {ACT_REDUCE, 7},
    [26][TokenEsquerda] = {ACT_REDUCE, 7},
    [26][TokenLimpar] = {ACT_REDUCE, 7},
    [26][TokenVoltarBase] = {ACT_REDUCE, 7},
    [26][TokenRep] = {ACT_REDUCE, 7},
    [26][TokenIf] = {ACT_REDUCE, 7},

    [27][TokenSensSujo] = {ACT_SHIFT, 35},
    [27][TokenSensObs] = {ACT_SHIFT, 36},
    [28][TokenLBrack] = {ACT_SHIFT, 32},

    [29][TokenEnd] = {ACT_REDUCE, 3},
    [29][TokenMover] = {ACT_REDUCE, 4},
    [29][TokenDireita] = {ACT_REDUCE, 4},
    [29][TokenEsquerda] = {ACT_REDUCE, 4},
    [29][TokenLimpar] = {ACT_REDUCE, 4},
    [29][TokenVoltarBase] = {ACT_REDUCE, 4},
    [29][TokenRep] = {ACT_REDUCE, 4},
    [29][TokenIf] = {ACT_REDUCE, 4},
    [29][TokenElse] = {ACT_SHIFT, 30},

    [30][TokenLBrack] = {ACT_SHIFT, 22},

    [31][TokenEnd] = {ACT_REDUCE, 5},
    [31][TokenMover] = {ACT_REDUCE, 5},
    [31][TokenDireita] = {ACT_REDUCE, 5},
    [31][TokenEsquerda] = {ACT_REDUCE, 5},
    [31][TokenLimpar] = {ACT_REDUCE, 5},
    [31][TokenVoltarBase] = {ACT_REDUCE, 5},
    [31][TokenRep] = {ACT_REDUCE, 5},
    [31][TokenIf] = {ACT_REDUCE, 5},

    [32][TokenMover] = {ACT_SHIFT, 37},
    [32][TokenDireita] = {ACT_SHIFT, 39},
    [32][TokenEsquerda] = {ACT_SHIFT, 41},
    [32][TokenLimpar] = {ACT_SHIFT, 43},
    [32][TokenVoltarBase] = {ACT_SHIFT, 45},
    [32][TokenRep] = {ACT_SHIFT, 47},
    [32][TokenIf] = {ACT_SHIFT, 51},
    [32][TokenRBrack] = {ACT_REDUCE, 8},

    [33][TokenRBrack] = {ACT_SHIFT, 34},

    [34][TokenEnd] = {ACT_REDUCE, 7},
    [34][TokenMover] = {ACT_REDUCE, 7},
    [34][TokenDireita] = {ACT_REDUCE, 7},
    [34][TokenEsquerda] = {ACT_REDUCE, 7},
    [34][TokenLimpar] = {ACT_REDUCE, 7},
    [34][TokenVoltarBase] = {ACT_REDUCE, 7},
    [34][TokenRep] = {ACT_REDUCE, 7},
    [34][TokenIf] = {ACT_REDUCE, 7},
    [34][TokenElse] = {ACT_REDUCE, 7},

    [35][TokenLBrack] = {ACT_REDUCE, 6},
    [36][TokenLBrack] = {ACT_REDUCE, 6},

    [37][TokenSemicolon] = {ACT_SHIFT, 38},
    [38][TokenMover] = {ACT_REDUCE, 3},
    [38][TokenDireita] = {ACT_REDUCE, 3},
    [38][TokenEsquerda] = {ACT_REDUCE, 3},
    [38][TokenLimpar] = {ACT_REDUCE, 3},
    [38][TokenVoltarBase] = {ACT_REDUCE, 3},
    [38][TokenRep] = {ACT_REDUCE, 3},
    [38][TokenIf] = {ACT_REDUCE, 3},
    [38][TokenRBrack] = {ACT_REDUCE, 3},

    [39][TokenSemicolon] = {ACT_SHIFT, 40},
    [40][TokenMover] = {ACT_REDUCE, 3},
    [40][TokenDireita] = {ACT_REDUCE, 3},
    [40][TokenEsquerda] = {ACT_REDUCE, 3},
    [40][TokenLimpar] = {ACT_REDUCE, 3},
    [40][TokenVoltarBase] = {ACT_REDUCE, 3},
    [40][TokenRep] = {ACT_REDUCE, 3},
    [40][TokenIf] = {ACT_REDUCE, 3},
    [40][TokenRBrack] = {ACT_REDUCE, 3},

    [41][TokenSemicolon] = {ACT_SHIFT, 42},
    [42][TokenMover] = {ACT_REDUCE, 3},
    [42][TokenDireita] = {ACT_REDUCE, 3},
    [42][TokenEsquerda] = {ACT_REDUCE, 3},
    [42][TokenLimpar] = {ACT_REDUCE, 3},
    [42][TokenVoltarBase] = {ACT_REDUCE, 3},
    [42][TokenRep] = {ACT_REDUCE, 3},
    [42][TokenIf] = {ACT_REDUCE, 3},
    [42][TokenRBrack] = {ACT_REDUCE, 3},

    [43][TokenSemicolon] = {ACT_SHIFT, 44},
    [44][TokenMover] = {ACT_REDUCE, 3},
    [44][TokenDireita] = {ACT_REDUCE, 3},
    [44][TokenEsquerda] = {ACT_REDUCE, 3},
    [44][TokenLimpar] = {ACT_REDUCE, 3},
    [44][TokenVoltarBase] = {ACT_REDUCE, 3},
    [44][TokenRep] = {ACT_REDUCE, 3},
    [44][TokenIf] = {ACT_REDUCE, 3},
    [44][TokenRBrack] = {ACT_REDUCE, 3},

    [45][TokenSemicolon] = {ACT_SHIFT, 46},
    [46][TokenMover] = {ACT_REDUCE, 3},
    [46][TokenDireita] = {ACT_REDUCE, 3},
    [46][TokenEsquerda] = {ACT_REDUCE, 3},
    [46][TokenLimpar] = {ACT_REDUCE, 3},
    [46][TokenVoltarBase] = {ACT_REDUCE, 3},
    [46][TokenRep] = {ACT_REDUCE, 3},
    [46][TokenIf] = {ACT_REDUCE, 3},
    [46][TokenRBrack] = {ACT_REDUCE, 3},

    [47][TokenInt] = {ACT_SHIFT, 48},
    [48][TokenLBrack] = {ACT_SHIFT, 49},

    [49][TokenMover] = {ACT_SHIFT, 37},
    [49][TokenDireita] = {ACT_SHIFT, 39},
    [49][TokenEsquerda] = {ACT_SHIFT, 41},
    [49][TokenLimpar] = {ACT_SHIFT, 43},
    [49][TokenVoltarBase] = {ACT_SHIFT, 45},
    [49][TokenRep] = {ACT_SHIFT, 47},
    [49][TokenIf] = {ACT_SHIFT, 51},
    [49][TokenRBrack] = {ACT_REDUCE, 8},

    [50][TokenMover] = {ACT_REDUCE, 4},
    [50][TokenDireita] = {ACT_REDUCE, 4},
    [50][TokenEsquerda] = {ACT_REDUCE, 4},
    [50][TokenLimpar] = {ACT_REDUCE, 4},
    [50][TokenVoltarBase] = {ACT_REDUCE, 4},
    [50][TokenRep] = {ACT_REDUCE, 4},
    [50][TokenIf] = {ACT_REDUCE, 4},
    [50][TokenRBrack] = {ACT_REDUCE, 4},

    [51][TokenSensSujo] = {ACT_SHIFT, 35},
    [51][TokenSensObs] = {ACT_SHIFT, 36},
    [52][TokenLBrack] = {ACT_SHIFT, 58},

    [53][TokenMover] = {ACT_REDUCE, 4},
    [53][TokenDireita] = {ACT_REDUCE, 4},
    [53][TokenEsquerda] = {ACT_REDUCE, 4},
    [53][TokenLimpar] = {ACT_REDUCE, 4},
    [53][TokenVoltarBase] = {ACT_REDUCE, 4},
    [53][TokenRep] = {ACT_REDUCE, 4},
    [53][TokenIf] = {ACT_REDUCE, 4},
    [53][TokenElse] = {ACT_SHIFT, 54},
    [53][TokenRBrack] = {ACT_REDUCE, 4},

    [54][TokenLBrack] = {ACT_SHIFT, 49},

    [55][TokenMover] = {ACT_REDUCE, 5},
    [55][TokenDireita] = {ACT_REDUCE, 5},
    [55][TokenEsquerda] = {ACT_REDUCE, 5},
    [55][TokenLimpar] = {ACT_REDUCE, 5},
    [55][TokenVoltarBase] = {ACT_REDUCE, 5},
    [55][TokenRep] = {ACT_REDUCE, 5},
    [55][TokenIf] = {ACT_REDUCE, 5},
    [55][TokenRBrack] = {ACT_REDUCE, 5},

    [56][TokenRBrack] = {ACT_SHIFT, 57},

    [57][TokenMover] = {ACT_REDUCE, 7},
    [57][TokenDireita] = {ACT_REDUCE, 7},
    [57][TokenEsquerda] = {ACT_REDUCE, 7},
    [57][TokenLimpar] = {ACT_REDUCE, 7},
    [57][TokenVoltarBase] = {ACT_REDUCE, 7},
    [57][TokenRep] = {ACT_REDUCE, 7},
    [57][TokenIf] = {ACT_REDUCE, 7},
    [57][TokenRBrack] = {ACT_REDUCE, 7},

    [58][TokenMover] = {ACT_SHIFT, 37},
    [58][TokenDireita] = {ACT_SHIFT, 39},
    [58][TokenEsquerda] = {ACT_SHIFT, 41},
    [58][TokenLimpar] = {ACT_SHIFT, 43},
    [58][TokenVoltarBase] = {ACT_SHIFT, 45},
    [58][TokenRep] = {ACT_SHIFT, 47},
    [58][TokenIf] = {ACT_SHIFT, 51},
    [58][TokenRBrack] = {ACT_REDUCE, 8},

    [59][TokenRBrack] = {ACT_SHIFT, 60},

    [60][TokenMover] = {ACT_REDUCE, 7},
    [60][TokenDireita] = {ACT_REDUCE, 7},
    [60][TokenEsquerda] = {ACT_REDUCE, 7},
    [60][TokenLimpar] = {ACT_REDUCE, 7},
    [60][TokenVoltarBase] = {ACT_REDUCE, 7},
    [60][TokenRep] = {ACT_REDUCE, 7},
    [60][TokenIf] = {ACT_REDUCE, 7},
    [60][TokenElse] = {ACT_REDUCE, 7},
    [60][TokenRBrack] = {ACT_REDUCE, 7}
};
