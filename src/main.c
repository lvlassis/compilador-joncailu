#include <string.h>
#include "parser.h"
#include "compiler.h"
#include "lexic/lexic.h"
#include "codegen.h"


static void print_help(void) {
    printf("Compilador joncailu\n\n");
    printf("Uso:\n\n");
    printf("  joncailu <input_file>\n");
    printf("      Gera o arquivo com nome genérico dentro da pasta onde você está ./out.py;\n\n");
    printf("  joncailu -l [--lexical] <input_file>\n");
    printf("      Faz apenas a análise léxica e te retorna a lista de tokens;\n\n");
    printf("  joncailu -s [--syntactic] <input_file>\n");
    printf("      Faz a análise léxica, a análise sintática, e printa apenas a Árvore Sintática Abstrata\n\n");
    printf("  joncailu -d [--debug] <input_file>\n");
    printf("      Faz ambas as análises. Mostra passo a passo as ações que foram tomadas, os tokens\n");
    printf("      que foram levados e o estado da pilha. Em seguida mostra a AST.\n\n");
    printf("  joncailu <input_file> -o <output_file>\n");
    printf("      Compila e salva no caminho especificado\n\n");
    printf("  joncailu -h [--help]\n");
    printf("      Mostra esta ajuda\n");
}

int main(int argc, char *argv[]) {

    const char *inputPath = NULL;
    const char *outputPath = "./out.py";
    int lexical = 0, syntactic = 0, generateCode = 1, debug = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0)
        {
            print_help();
            return 0;
        }
        else if (strcmp(argv[i], "--lexical") == 0)
        {
            lexical = 1;
            generateCode = 0;
        }
        else if (strcmp(argv[i], "--syntactic") == 0)
        {
            syntactic = 1;
            generateCode = 0;
        }
        else if (strcmp(argv[i], "--debug") == 0)
        {
            generateCode = 0;
            debug = 1;
        }

        else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 < argc) {
                generateCode = 1;
                outputPath = argv[++i]; // Consome o próximo argumento como arquivo de saída
            } else {
                fprintf(stderr, "Error: the -o flag requires a file name.\n");
                return 1;
            }
        }

        else if (argv[i][0] == '-' && argv[i][1] != '\0') {
            for (int j = 1; argv[i][j] != '\0'; j++) {
                switch (argv[i][j]) {
                    case 'l': 
                        lexical = 1;
                        generateCode = 0;
                        break;
                    case 's': 
                        syntactic = 1;
                        generateCode = 0;
                        break;
                    case 'd':
                        debug = 1;
                        generateCode = 0;
                        break;
                    default:
                        fprintf(stderr, "Error: unknown flag'-%c'\n", argv[i][j]);
                        return 1;
                }
            }
        }

        else {
            inputPath = argv[i];
        }
    }

    // for (int i = 1; i < argc; i++)
    // {
    //     if (strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--lexical") == 0)
    //         lexical = 1;
    //     if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--syntactic") == 0)
    //         syntactic = 1;
    //     if (strcmp(argv[i], "-o") == 0)
    //         generateCode = 1;
    //     else
    //         path = argv[i];
    // }

    if (inputPath == NULL)
    {
        printf("joncailu: wrong number of arguments.\n");
        printf("Try 'joncailu [-l|--lexical] <source_path> -o <output_path>'\n\n");
        return 1;
    }

    CompilerContext ctx;
    if (!init_compiler_from_path(&ctx, inputPath))
    {
        fprintf(stderr, "Couldn't open file %s", inputPath);
        return 1;
    }

    //if (lexical && !debug)
    //    lexic_analyze(&ctx);

    
    ASTNode rootNode;
    initNode(&rootNode);
    if (parser_parse(&ctx, &rootNode, lexical, syntactic, debug))
    {
        return 1;
    }

    if (generateCode)
    {
        FILE *out = fopen(outputPath, "w");
        if (out == NULL)
        {
            fprintf(stderr, "Couldn't create file %s\n", outputPath);
            return 1;
        }

        init_python_file(out);
        generate_python(&rootNode, out, 0);

        fclose(out);
        printf("\nOut: %s\n", outputPath);
    }
    

    return 0;
}
