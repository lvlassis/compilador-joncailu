#ifndef LEXIC_H
#define LEXIC_H

#include "token.h"
#include "../compiler.h"

Token lexic_read_token(CompilerContext* ctx);
// Sempre que chamada, calcula e retorna o próximo token do código fonte.

Token lexic_peek_token(CompilerContext* ctx);
// Função que retorna qual o próximo token, sem efetivamente consumir ele.

int lexic_analyze(CompilerContext* ctx);
// Executa a análise léxica completa sobre o contexto, imprimindo cada token encontrado.
// Retorna 1 se nenhum erro léxico foi encontrado, 0 caso contrário.

#endif // LEXIC_H
