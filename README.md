# Compilador joncailu

## Uso

1. `jocailu <input_file>`
Gera o arquivo com nome genérico dentro da pasta onde você está ./out.py;

2. `joncailu -l [--lexical] <input_file>`
Faz apenas a análise léxica e te retorna a lista de tokens;

3. `joncailu -s [syntactic] <input_file>`
Faz a análise léxica, a análise sintática, e printa apenas a Árvore Sintática Abstrata

4. `joncailu -d [--debug] <input_file>`
Faz ambas as análises. Mostra passo a passo as ações que foram tomadas, os tokens que foram levados e o estado da pilha. Em seguida mostra a AST.

5. `joncailu <input_file> -o <output_file>`
Compila e salva no caminho especificado
