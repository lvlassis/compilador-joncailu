#include <stdio.h>
#include <stdlib.h>
#include "compiler.h"
#include "lexic/lexic.h"

typedef struct
{
    const char *path;
    int expect_success;
} LexicalCase;

// Casos de teste da análise léxica.
// Para adicionar um novo caso, basta incluir o arquivo .jkl em tests/ e registrá-lo aqui.
static const LexicalCase LEXICAL_CASES[] = {
    {"tests/teste_lexico_correto.jkl", 1},
    {"tests/teste_lexico_arroba.jkl", 0},
};

static const size_t NUM_LEXICAL_CASES = sizeof(LEXICAL_CASES) / sizeof(LEXICAL_CASES[0]);

static int run_lexical_case(const LexicalCase *test_case)
{
    CompilerContext ctx;
    if (!init_compiler_from_path(&ctx, test_case->path))
    {
        fprintf(stderr, "Nao foi possivel abrir o arquivo '%s'\n", test_case->path);
        exit(1);
    }

    int success = lexic_analyze(&ctx);

    int passed = (success == test_case->expect_success);
    printf("[%s] %s (esperado: %s, obtido: %s)\n",
        passed ? "PASS" : "FAIL",
        test_case->path,
        test_case->expect_success ? "sucesso" : "erro",
        success ? "sucesso" : "erro");

    return passed;
}

int main(void)
{
    int failures = 0;

    printf("== Testes de analise lexica ==\n");
    for (size_t i = 0; i < NUM_LEXICAL_CASES; i++)
    {
        if (!run_lexical_case(&LEXICAL_CASES[i]))
            failures++;
    }

    printf("\n%zu/%zu testes passaram.\n", NUM_LEXICAL_CASES - failures, NUM_LEXICAL_CASES);

    return failures > 0 ? 1 : 0;
}
