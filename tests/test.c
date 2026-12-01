#include <stdio.h>
#include <stdlib.h>
#include "compiler.h"
#include "lexic/lexic.h"
#include "parser.h"

typedef struct
{
    const char *path;
    int expect_success;
} TestCase;

// Casos de teste da análise léxica.
// Para adicionar um novo caso, basta incluir o arquivo .jkl em tests/ e registrá-lo aqui.
static const TestCase LEXICAL_CASES[] = {
    {"tests/teste_lexico_correto.jkl", 1},
    {"tests/teste_lexico_arroba.jkl", 0},
};

static const size_t NUM_LEXICAL_CASES = sizeof(LEXICAL_CASES) / sizeof(LEXICAL_CASES[0]);

// Casos de teste da análise sintática.
// Para adicionar um novo caso, basta incluir o arquivo .jkl em tests/ e registrá-lo aqui.
static const TestCase SYNTACTIC_CASES[] = {
    {"tests/teste_sintatico_correto.jkl", 1},
    {"tests/teste_sintatico_FechaChave.jkl", 0},
    {"tests/teste_sintatico_ID.jkl", 0},
    {"tests/teste_sintatico_NUM.jkl", 0},
    {"tests/teste_sintatico_PontoVirgula.jkl", 0},
    {"tests/teste_sintatico_sensor.jkl", 0},
};

static const size_t NUM_SYNTACTIC_CASES = sizeof(SYNTACTIC_CASES) / sizeof(SYNTACTIC_CASES[0]);

static void print_result(const TestCase *test_case, int success)
{
    int passed = (success == test_case->expect_success);
    printf("[%s] %s (esperado: %s, obtido: %s)\n",
        passed ? "PASS" : "FAIL",
        test_case->path,
        test_case->expect_success ? "sucesso" : "erro",
        success ? "sucesso" : "erro");
}

static int run_lexical_case(const TestCase *test_case)
{
    CompilerContext ctx;
    if (!init_compiler_from_path(&ctx, test_case->path))
    {
        fprintf(stderr, "Nao foi possivel abrir o arquivo '%s'\n", test_case->path);
        exit(1);
    }

    int success = lexic_analyze(&ctx);

    print_result(test_case, success);

    return success == test_case->expect_success;
}

static int run_syntactic_case(const TestCase *test_case)
{
    CompilerContext ctx;
    if (!init_compiler_from_path(&ctx, test_case->path))
    {
        fprintf(stderr, "Nao foi possivel abrir o arquivo '%s'\n", test_case->path);
        exit(1);
    }

    ASTNode rootNode;
    initNode(&rootNode);

    // parser_parse retorna 0 em caso de sucesso e 1 em caso de erro de sintaxe.
    int success = (parser_parse(&ctx, &rootNode, 0, 0, 0) == 0);

    print_result(test_case, success);

    return success == test_case->expect_success;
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

    printf("\n== Testes de analise sintatica ==\n");
    for (size_t i = 0; i < NUM_SYNTACTIC_CASES; i++)
    {
        if (!run_syntactic_case(&SYNTACTIC_CASES[i]))
            failures++;
    }

    size_t total = NUM_LEXICAL_CASES + NUM_SYNTACTIC_CASES;
    printf("\n%zu/%zu testes passaram.\n", total - failures, total);

    return failures > 0 ? 1 : 0;
}
