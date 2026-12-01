#include <string.h>
#include "parser.h"
#include "compiler.h"
#include "lexic/lexic.h"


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
    return parser_parse(&ctx);
}
