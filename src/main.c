#include "parser.h"
#include "compiler.h"
#include "codegen.h"


int main(int argc, char *argv[]) {

    if (argc != 2)
    {
        printf("joncailu: wrong number of arguments.\n");
        printf("Try 'joncailu <file_path>'\n\n");
        return 1;
    }

    FILE *file_pointer = fopen(argv[1], "r");
    if (!file_pointer)
    {
        fprintf(stderr, "Couldn't open file %s", argv[1]);
        return 1;
    }

    // Inicializa o contexto do compilador
    // com examples/quadradinho.jkl
    CompilerContext ctx;
    init_compiler(&ctx, file_pointer);

    // Executa a compilação!
    ASTNode rootNode;
    initNode(&rootNode);
    parser_parse(&ctx, &rootNode);

    FILE *out = fopen("out.py", "w");
    if (out == NULL)
    {
        perror("Erro ao criar o arquivo saida.py");
        return 1;
    }

    generate_python(&rootNode, out, 0);

    fclose(out);
    printf("Arquivo saida.py gerado com sucesso!\n");

    return 0;
}
