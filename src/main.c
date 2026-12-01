#include <string.h>
#include "parser.h"
#include "compiler.h"
#include "lexic/lexic.h"
#include "codegen.h"


int main(int argc, char *argv[]) {

    const char *path = NULL;
    int lexical_only = 0;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--lexical") == 0)
            lexical_only = 1;
        else
            path = argv[i];
    }

    if (path == NULL)
    {
        printf("joncailu: wrong number of arguments.\n");
        printf("Try 'joncailu [-l|--lexical] <file_path>'\n\n");
        return 1;
    }

    CompilerContext ctx;
    if (!init_compiler_from_path(&ctx, path))
    {
        fprintf(stderr, "Couldn't open file %s", path);
        return 1;
    }

    if (lexical_only)
        return lexic_analyze(&ctx) ? 0 : 1;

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
