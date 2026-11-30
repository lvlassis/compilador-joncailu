#include <stdio.h>

#define NUM_ESTADOS 37
#define NUM_SIMBOLOS 24
#define ACC 999
#define ERRO 0

typedef enum {
    NT_PROGRAMA = 0,
    NT_LISTA_COMANDOS = 1,
    NT_COMANDO = 2,
    NT_BLOCO = 3,
    NT_SENSOR = 4,
    TOK_PROGRAMA = 5,
    TOK_ID = 6,
    TOK_INICIO = 7,
    TOK_FIM = 8,
    TOK_MOVER = 9,
    TOK_DIREITA = 10,
    TOK_PONTO_VIRGULA = 11,
    TOK_ESQUERDA = 12,
    TOK_LIMPAR = 13,
    TOK_VOLTAR_BASE = 14,
    TOK_REPETIR = 15,
    TOK_NUMERO = 16,
    TOK_SE = 17,
    TOK_SENAO = 18,
    TOK_SUJO = 19,
    TOK_OBSTACULO = 20,
    TOK_ABRE_CHAVES = 21,
    TOK_FECHA_CHAVES = 22,
    TOK_EOF = 23
} Simbolo;

/*
 * Convencao da Tabela:
 *   > 0  : Shift (sN) ou Goto (N)
 *   < 0  : Reduce (rN -> -N)
 *   999  : Accept (Acc)
 *   0    : Erro (posicoes omitidas sao zero-inicializadas)
 */
const int tabela_lr[NUM_ESTADOS][NUM_SIMBOLOS] = {
    [0][NT_PROGRAMA] = 1, 
    [0][TOK_PROGRAMA] = 2, 

    [1][TOK_EOF] = 999, 

    [2][TOK_ID] = 3, 

    [3][TOK_INICIO] = 4, 

    [4][NT_LISTA_COMANDOS] = 5, 
    [4][NT_COMANDO] = 7, 
    [4][TOK_MOVER] = 9, 
    [4][TOK_DIREITA] = 11, 
    [4][TOK_ESQUERDA] = 13, 
    [4][TOK_LIMPAR] = 15, 
    [4][TOK_VOLTAR_BASE] = 17, 
    [4][TOK_REPETIR] = 19, 
    [4][TOK_SE] = 27, 

    [5][TOK_FIM] = 6, 

    [6][TOK_EOF] = -2, 

    [7][NT_LISTA_COMANDOS] = 8, 
    [7][NT_COMANDO] = 7, 
    [7][TOK_MOVER] = 9, 
    [7][TOK_DIREITA] = 11, 
    [7][TOK_ESQUERDA] = 13, 
    [7][TOK_LIMPAR] = 15, 
    [7][TOK_VOLTAR_BASE] = 17, 
    [7][TOK_REPETIR] = 19, 
    [7][TOK_SE] = 27, 

    [8][TOK_EOF] = -2, 

    [9][TOK_PONTO_VIRGULA] = 10, 

    [10][TOK_EOF] = -4, 

    [11][TOK_PONTO_VIRGULA] = 12, 

    [12][TOK_EOF] = -5, 

    [13][TOK_PONTO_VIRGULA] = 14, 

    [14][TOK_EOF] = -6, 

    [15][TOK_PONTO_VIRGULA] = 16, 

    [16][TOK_EOF] = -7, 

    [17][TOK_PONTO_VIRGULA] = 18, 

    [18][TOK_EOF] = -8, 

    [19][TOK_NUMERO] = 20, 

    [20][NT_BLOCO] = 21, 
    [20][TOK_ABRE_CHAVES] = 22, 

    [21][TOK_EOF] = -9, 

    [22][NT_LISTA_COMANDOS] = 25, 
    [22][NT_COMANDO] = 23, 
    [22][TOK_MOVER] = 9, 
    [22][TOK_DIREITA] = 11, 
    [22][TOK_ESQUERDA] = 13, 
    [22][TOK_LIMPAR] = 15, 
    [22][TOK_VOLTAR_BASE] = 17, 
    [22][TOK_REPETIR] = 19, 
    [22][TOK_SE] = 27, 

    [23][NT_LISTA_COMANDOS] = 24, 
    [23][NT_COMANDO] = 23, 
    [23][TOK_MOVER] = 9, 
    [23][TOK_DIREITA] = 11, 
    [23][TOK_ESQUERDA] = 13, 
    [23][TOK_LIMPAR] = 15, 
    [23][TOK_VOLTAR_BASE] = 17, 
    [23][TOK_REPETIR] = 19, 
    [23][TOK_SE] = 27, 

    [24][TOK_EOF] = -2, 

    [25][TOK_FECHA_CHAVES] = 26, 

    [26][TOK_EOF] = -14, 

    [27][NT_SENSOR] = 28, 
    [27][TOK_SUJO] = 35, 
    [27][TOK_OBSTACULO] = 36, 

    [28][NT_BLOCO] = 29, 
    [28][TOK_ABRE_CHAVES] = 32, 

    [29][TOK_SENAO] = 30, 
    [29][TOK_EOF] = -10, 

    [30][NT_BLOCO] = 31, 
    [30][TOK_ABRE_CHAVES] = 22, 

    [31][TOK_EOF] = -11, 

    [32][NT_LISTA_COMANDOS] = 33, 
    [32][NT_COMANDO] = 23, 
    [32][TOK_MOVER] = 9, 
    [32][TOK_DIREITA] = 11, 
    [32][TOK_ESQUERDA] = 13, 
    [32][TOK_LIMPAR] = 15, 
    [32][TOK_VOLTAR_BASE] = 17, 
    [32][TOK_REPETIR] = 19, 
    [32][TOK_SE] = 27, 

    [33][TOK_FECHA_CHAVES] = 34, 

    [34][TOK_EOF] = -14, 

    [35][TOK_EOF] = -12, 

    [36][TOK_EOF] = -13, 
};
