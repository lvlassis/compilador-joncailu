import json

# Símbolos exatamente na ordem das colunas (índices 0 a 23)
simbolos = [
    # Não-terminais (GOTO: colunas 0 a 4)
    "programa", "lista_comandos", "comando", "bloco", "sensor",
    # Terminais (ACTION: colunas 5 a 23)
    "PROGRAMA", "ID", "INICIO", "FIM", "MOVER", "DIREITA",
    "PONTO_VIRGULA", "ESQUERDA", "LIMPAR", "VOLTAR_BASE",
    "REPETIR", "NUMERO", "SE", "SENAO", "SUJO", "OBSTACULO",
    "ABRE_CHAVES", "FECHA_CHAVES", "EOF"  # '$' mapeado para EOF
]

# Dados extraídos da planilha (Estado: {Coluna: Ação})
# Convenção sugerida:
#   > 0 : Shift (sN -> +N) ou Goto (N -> +N)
#   < 0 : Reduce (rN -> -N)
# 999 : Accept (Acc)
#   0 : Erro / Vazio
transicoes = {
    0:  {"programa": 1, "PROGRAMA": 2},
    1:  {"EOF": 999},
    2:  {"ID": 3},
    3:  {"INICIO": 4},
    4:  {"lista_comandos": 5, "comando": 7, "MOVER": 9, "DIREITA": 11, "ESQUERDA": 13, "LIMPAR": 15, "VOLTAR_BASE": 17, "REPETIR": 19, "SE": 27},
    5:  {"FIM": 6},
    6:  {"EOF": -2},
    7:  {"lista_comandos": 8, "comando": 7, "MOVER": 9, "DIREITA": 11, "ESQUERDA": 13, "LIMPAR": 15, "VOLTAR_BASE": 17, "REPETIR": 19, "SE": 27},
    8:  {"EOF": -2},
    9:  {"PONTO_VIRGULA": 10},
    10: {"EOF": -4},
    11: {"PONTO_VIRGULA": 12},
    12: {"EOF": -5},
    13: {"PONTO_VIRGULA": 14},
    14: {"EOF": -6},
    15: {"PONTO_VIRGULA": 16},
    16: {"EOF": -7},
    17: {"PONTO_VIRGULA": 18},
    18: {"EOF": -8},
    19: {"NUMERO": 20},
    20: {"bloco": 21, "ABRE_CHAVES": 22},
    21: {"EOF": -9},
    22: {"lista_comandos": 25, "comando": 23, "MOVER": 9, "DIREITA": 11, "ESQUERDA": 13, "LIMPAR": 15, "VOLTAR_BASE": 17, "REPETIR": 19, "SE": 27},
    23: {"lista_comandos": 24, "comando": 23, "MOVER": 9, "DIREITA": 11, "ESQUERDA": 13, "LIMPAR": 15, "VOLTAR_BASE": 17, "REPETIR": 19, "SE": 27},
    24: {"EOF": -2},
    25: {"FECHA_CHAVES": 26},
    26: {"EOF": -14},
    27: {"sensor": 28, "SUJO": 35, "OBSTACULO": 36},
    28: {"bloco": 29, "ABRE_CHAVES": 32},
    29: {"SENAO": 30, "EOF": -10},
    30: {"bloco": 31, "ABRE_CHAVES": 22},
    31: {"EOF": -11},
    32: {"lista_comandos": 33, "comando": 23, "MOVER": 9, "DIREITA": 11, "ESQUERDA": 13, "LIMPAR": 15, "VOLTAR_BASE": 17, "REPETIR": 19, "SE": 27},
    33: {"FECHA_CHAVES": 34},
    34: {"EOF": -14},
    35: {"EOF": -12},
    36: {"EOF": -13},
}

NUM_ESTADOS = 37
NUM_SIMBOLOS = len(simbolos)

def gerar_codigo_c():
    linhas = []
    linhas.append("#include <stdio.h>\n")
    linhas.append(f"#define NUM_ESTADOS {NUM_ESTADOS}")
    linhas.append(f"#define NUM_SIMBOLOS {NUM_SIMBOLOS}")
    linhas.append("#define ACC 999")
    linhas.append("#define ERRO 0\n")

    # Gera o enum para indexar as colunas facilmente em C
    linhas.append("typedef enum {")
    for idx, simb in enumerate(simbolos):
        prefixo = "NT_" if idx < 5 else "TOK_"
        virgula = "," if idx < NUM_SIMBOLOS - 1 else ""
        linhas.append(f"    {prefixo}{simb.upper()} = {idx}{virgula}")
    linhas.append("} Simbolo;\n")

    # Comentário de cabeçalho da matriz
    cabecalho = "    // " + " ".join(f"{s[:6]:>6}" for s in simbolos)
    linhas.append("/*")
    linhas.append(" * Convencao da Tabela:")
    linhas.append(" *   > 0  : Shift (sN) ou Goto (N)")
    linhas.append(" *   < 0  : Reduce (rN -> -N)")
    linhas.append(" *   999  : Accept (Acc)")
    linhas.append(" *   0    : Erro")
    linhas.append(" */")
    linhas.append("const int tabela_lr[NUM_ESTADOS][NUM_SIMBOLOS] = {")
    linhas.append(cabecalho)

    for estado in range(NUM_ESTADOS):
        row = []
        acoes_estado = transicoes.get(estado, {})
        for simb in simbolos:
            val = acoes_estado.get(simb, 0)
            row.append(f"{val:>6}")
        virgula = "," if estado < NUM_ESTADOS - 1 else " "
        linhas.append(f"    {{ {', '.join(row)} }}{virgula} // Estado {estado}")

    linhas.append("};\n")
    return "\n".join(linhas)

if __name__ == "__main__":
    codigo_c = gerar_codigo_c()
    with open("tabela_lr.h", "w", encoding="utf-8") as f:
        f.write(codigo_c)
    print(codigo_c)