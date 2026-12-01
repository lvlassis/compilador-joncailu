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

    if (node->type == AST_PROGRAM) {
        generate_python(node->block, out, 0);
        return;
    }

    if (node->type == AST_BLOCK) {
        if (node->block == NULL || node->block->type == AST_IRRELEVANT) {
            fprintf(out, "%*spass\n", indent * 4, "");
        } else {
            generate_python(node->block, out, indent);
        }
        return;
    }

    if (node->nttype == NT_CommandList) {
        if (node->type != AST_IRRELEVANT) {
            generate_python(node->block, out, indent);
            generate_python(node->next, out, indent);
        }
        return;
    }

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