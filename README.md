# Compilador joncailu

Compilador da linguagem Joncailu, que compila para Python. Linguagem desenvolvida para a matéria de 
compiladores do curso de Engenharia de Computação da Universidade Federal de Goiás, ministrada pela 
professor Rubens de Castro Pereira.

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

## Instalação

```bash
git clone https://github.com/lvlassis/compilador-joncailu.git
cd compilador-joncailu
make build
```

## Exemplo

```bash
./bin/joncailu examples/quadradinho.jkl -o quadradinho.py
python quadradinho.py
```

## Documentação
- [Definição da linguagem](docs/definicao_linguagem.md)
- [Diagrama de Estados LR](docs/assets/diagrama_estados_lr.png)
- [Tabela de Estados](docs/assets/tabela_de_estados.xlsx)

## Autores
- [Jonathas dos Santos](https://github.com/Jonathas3621)
- [Lucas Vinícius de L. Assis](https://github.com/lvlassis)
- [Caio Mota](https://github.com/Caio-Mota)

