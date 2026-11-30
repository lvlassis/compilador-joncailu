# Definição da Nossa Linguagem

## Tokens

| Token            | Categoria          | Lexema(s) / Exemplo                      |
|------------------|---------------------|-------------------------------------------|
| `TokenProg`      | Palavra reservada   | `programa`                                |
| `TokenStart`     | Palavra reservada   | `inicio`                                  |
| `TokenEnd`       | Palavra reservada   | `fim`                                     |
| `TokenRep`       | Palavra reservada   | `repetir`                                 |
| `TokenIf`        | Palavra reservada   | `se`                                      |
| `TokenElse`      | Palavra reservada   | `senao`                                   |
| `TokenSens`      | Palavra reservada   | `sujo`, `obstaculo`                       |
| `TokenID`        | Identificador       | nomes de programa e demais identificadores|
| `TokenInt`       | Número              | sequência de dígitos, ex: `123`           |
| `TokenLBrack`    | Delimitador         | `{`                                       |
| `TokenRBrack`    | Delimitador         | `}`                                       |
| `TokenSemicolon` | Delimitador         | `;`                                       |
| `TokenIgn`       | Ignorado            | espaço, tabulação, quebra de linha        |
| `TokenComment`   | Comentário          | `#` até o fim da linha                    |
| `TokenEOF`       | Fim de arquivo      | -                                          |
| `TokenNULL`      | Erro léxico         | caractere não reconhecido                 |

> **Observação:** a gramática do professor é a base imutável da linguagem. Como ela não define parênteses, vírgula, operadores binários/unários nem operadores de comparação (`>`, `<`, `=`, `!=`, `>=`, `<=`), os tokens `TokenLParen`, `TokenRParen`, `TokenComma`, `TokenBinop` e `TokenUnop` foram removidos da tabela e comentados no código (`token.h`, `token.c`, `automaton.c`, `lexic.c`). Os caracteres correspondentes (`( ) , + - / % > < | & = !`) agora resultam em `TokenNULL` (erro léxico).
>
> **Observação 2:** os terminais usados na gramática abaixo (`MOVER`, `DIREITA`, `ESQUERDA`, `LIMPAR`, `VOLTAR_BASE`, `NUMERO`, `PONTO_VIRGULA`, `ABRE_CHAVES`, `FECHA_CHAVES`) ainda não têm `TokenType` dedicado nem entrada em `KEYWORDS` — hoje seriam lidos como `TokenID`/`TokenInt`/delimitadores genéricos. É um ponto pendente de alinhamento entre a gramática e o léxico.

## Gramática
`programa` ->  
	`PROGRAMA` `ID` `INICIO` `lista_comandos` `FIM` 

`lista_comandos` ->
	`comando` `lista_comandos`
	| `ε` 

`Comando` ->
	`MOVER` `PONTO_VIRGULA` 
    | `DIREITA` `PONTO_VIRGULA` 
    | `ESQUERDA` `PONTO_VIRGULA` 
    | `LIMPAR` `PONTO_VIRGULA` 
    | `VOLTAR_BASE` `PONTO_VIRGULA` 
    | `REPETIR` `NUMERO` `bloco` 
    | `SE` `sensor` `bloco` 
    | `SE` `sensor` `bloco` `SENAO` `bloco`

`Sensor` ->
    `SUJO` 
    | `OBSTACULO` 

`bloco` ->
    `ABRE_CHAVES` `lista_comandos` `FECHA_CHAVES` 

## Tradução
Segue um exemplo de tradução do programa para comandos Python: 
```
mover; 
direita; 
limpar; 
```
Tradução: 
```
robo.mover() 
robo.direita() 
robo.limpar() 
```