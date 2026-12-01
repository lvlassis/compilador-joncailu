#include "codegen.h"

const char* get_python_func(TokenType t) {
    switch (t) {
        case TokenMover:      return "mover()";
        case TokenDireita:    return "direita()";
        case TokenEsquerda:   return "esquerda()";
        case TokenLimpar:     return "limpar()";
        case TokenVoltarBase: return "voltar_base()";
        case TokenSensSujo:   return "sensor_sujo()";
        case TokenSensObs:    return "sensor_obstaculo()";
        default:              return "pass";
    }
}

void generate_python(ASTNode *node, FILE *out, int indent) {
    if (node == NULL) return;

    // 1. Se for o nó raiz do programa, entra no bloco principal
    if (node->type == AST_PROGRAM) {
        fprintf(out, "# Programa gerado automaticamente\n");
        generate_python(node->block, out, 0);
        return;
    }

    // 2. Se for um AST_BLOCK ({ ... }), apenas repassa a indentação atual para dentro dele
    if (node->type == AST_BLOCK) {
        if (node->block == NULL || node->block->type == AST_IRRELEVANT) {
            fprintf(out, "%*spass\n", indent * 4, "");
        } else {
            generate_python(node->block, out, indent);
        }
        return;
    }

    // 3. Se for um nó de lista (Regra 2: block = comando atual, next = resto da lista)
    if (node->nttype == NT_CommandList) {
        if (node->type != AST_IRRELEVANT) {
            generate_python(node->block, out, indent);
            generate_python(node->next, out, indent);
        }
        return;
    }

    // 4. Comandos reais (AST_CMD)
    if (node->type == AST_CMD) {
        // Imprime a indentação da linha atual
        fprintf(out, "%*s", indent * 4, "");

        if (node->condition != NULL) {
            // É um IF (com ou sem ELSE)
            fprintf(out, "if %s:\n", get_python_func(node->condition->ttype));
            generate_python(node->block, out, indent + 1);

            if (node->else_block != NULL) {
                fprintf(out, "%*selse:\n", indent * 4, "");
                generate_python(node->else_block, out, indent + 1);
            }
        }
        else if (node->rep > 0) {
            // É um REPETIR
            fprintf(out, "for _ in range(%d):\n", node->rep);
            generate_python(node->block, out, indent + 1);
        }
        else {
            // É um comando simples (mover, direita, etc.)
            fprintf(out, "%s\n", get_python_func(node->ttype));
        }
    }
}