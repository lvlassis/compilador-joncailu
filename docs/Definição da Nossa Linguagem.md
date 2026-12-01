# Definição da Nossa Linguagem

## Tokens

| Token             | Categoria         | Lexema(s) / Exemplo                        |
| ----------------- | ----------------- | ------------------------------------------ |
| `TokenProg`       | Palavra reservada | `programa`                                 |
| `TokenStart`      | Palavra reservada | `inicio`                                   |
| `TokenEnd`        | Palavra reservada | `fim`                                      |
| `TokenRep`        | Palavra reservada | `repetir`                                  |
| `TokenIf`         | Palavra reservada | `se`                                       |
| `TokenElse`       | Palavra reservada | `senao`                                    |
| `TokenSens`       | Palavra reservada | `sujo`, `obstaculo`                        |
| `TokenMover`      | Palavra reservada | `mover`                                    |
| `TokenDireita`    | Palavra reservada | `direita`                                  |
| `TokenEsquerda`   | Palavra reservada | `esquerda`                                 |
| `TokenLimpar`     | Palavra reservada | `limpar`                                   |
| `TokenVoltarBase` | Palavra reservada | `voltar_base`                              |
| `TokenID`         | Identificador     | nomes de programa e demais identificadores |
| `TokenInt`        | Número            | sequência de dígitos, ex: `123` (`NUMERO`) |
| `TokenLBrack`     | Delimitador       | `{` (`ABRE_CHAVES`)                        |
| `TokenRBrack`     | Delimitador       | `}` (`FECHA_CHAVES`)                       |
| `TokenSemicolon`  | Delimitador       | `;` (`PONTO_VIRGULA`)                      |
| `TokenIgn`        | Ignorado          | espaço, tabulação, quebra de linha         |
| `TokenComment`    | Comentário        | `#` até o fim da linha                     |
| `TokenEOF`        | Fim de arquivo    | -                                          |
| `TokenNULL`       | Erro léxico       | caractere não reconhecido                  |

## Gramática
1. `programa` ->   `PROGRAMA` `ID` `INICIO` `lista_comandos` `FIM` 
2. `lista_comandos` ->
	`comando` `lista_comandos`
	| `ε` 
3. `Comando` ->
	`MOVER` `PONTO_VIRGULA` 
    | `DIREITA` `PONTO_VIRGULA` 
    | `ESQUERDA` `PONTO_VIRGULA` 
    | `LIMPAR` `PONTO_VIRGULA` 
    | `VOLTAR_BASE` `PONTO_VIRGULA` 
    | `REPETIR` `NUMERO` `bloco` 
    | `SE` `sensor` `bloco` 
    | `SE` `sensor` `bloco` `SENAO` `bloco`
4. `Sensor` ->
	`SUJO` 
	| `OBSTACULO` 
5. `bloco` ->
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