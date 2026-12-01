#include <stdio.h>
#include <stdlib.h>
#include "include/compiler.h"
#include "include/lexic.h"
#include "include/token.h"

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

static char *read_file(const char *path)
{
    FILE *file = fopen(path, "rb");
    if (file == NULL)
    {
        fprintf(stderr, "Nao foi possivel abrir o arquivo '%s'\n", path);
        exit(1);
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buffer = (char *) malloc(size + 1);
    fread(buffer, 1, size, file);
    buffer[size] = '\0';

    fclose(file);
    return buffer;
}

// Roda a análise léxica completa sobre o código fonte, retornando 1 caso nenhum
// erro léxico tenha sido encontrado (nenhum TokenNULL produzido), 0 caso contrário.
static int run_lexical_analysis(const char *source_code)
{
    CompilerContext ctx;
    ctx.source_code = (char *) source_code;
    ctx.current_pos = 0;
    ctx.row = 0;
    ctx.column = 0;

    int success = 1;
    Token token;
    do
    {
        token = lexic_read_token(&ctx);

        if (token.type == TokenNULL)
            success = 0;

        if (token.type != TokenEOF)
            free_token(&token);
    } while (token.type != TokenEOF);

    return success;
}

static int run_lexical_case(const LexicalCase *test_case)
{
    char *source_code = read_file(test_case->path);
    int success = run_lexical_analysis(source_code);
    free(source_code);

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
