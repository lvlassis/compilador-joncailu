# Linguagem Joncailu (.jkl)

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
| `TokenInt`        | Número            | sequência de dígitos, ex: `123`            |
| `TokenLBrack`     | Delimitador       | `{`                                        |
| `TokenRBrack`     | Delimitador       | `}`                                        |
| `TokenSemicolon`  | Delimitador       | `;`                                        |
| `TokenIgn`        | Ignorado          | espaço, tabulação, quebra de linha         |
| `TokenComment`    | Comentário        | `#` até o fim da linha                     |
| `TokenEOF`        | Fim de arquivo    | -                                          |
| `TokenNULL`       | Erro léxico       | caractere não reconhecido                  |

## Gramática
- `*programa` -> `programa`
- `programa` -> `PROGRAMA` `ID` `INICIO` `lista_comandos` `FIM` 
- `lista_comandos` ->
  - `comando` `lista_comandos`
  - | `ε` 
- `Comando` ->
  - `MOVER` `PONTO_VIRGULA` 
  - | `DIREITA` `PONTO_VIRGULA` 
  - | `ESQUERDA` `PONTO_VIRGULA` 
  - | `LIMPAR` `PONTO_VIRGULA` 
  - | `VOLTAR_BASE` `PONTO_VIRGULA` 
  - | `REPETIR` `NUMERO` `bloco` 
  - | `SE` `sensor` `bloco` 
  - | `SE` `sensor` `bloco` `SENAO` `bloco`
- `Sensor` ->
  - `SUJO` 
  - | `OBSTACULO` 
- `bloco` ->
  - `ABRE_CHAVES` `lista_comandos` `FECHA_CHAVES` 

## Diagrama de Estados LR
![Diagrama de Estados LR](assets/diagrama_estados_lr.svg)
## Tabela de Estados
[Tabela de Estados](assets/tabela_de_estados.xlsx)
