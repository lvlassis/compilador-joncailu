#include "include/parser.h"
#include "include/compiler.h"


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
    parser_parse(&ctx);

    return 0;
}
