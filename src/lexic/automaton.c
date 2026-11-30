#include <stdio.h>
#include "include/lexic/token.h"
#include "include/lexic/automaton.h"

int handle_state_transition(StateType *state, char caracter)
{
    StateType newState = Undefined;
    TokenType tokenType = infer_token_from_initial_char(caracter);

    switch (tokenType) {
            case TokenEOF:
                newState = StateEOF;
                break;
            case TokenLBrack:
            case TokenRBrack:
            case TokenSemicolon:
            // TokenLParen, TokenRParen e TokenComma comentados:
            // a gramatica atual nao usa parenteses nem virgula.
            // case TokenLParen:
            // case TokenRParen:
            // case TokenComma:
                newState = Markup;
                break;
            // TokenBinop comentado (junto com TokenUnop, em token.h):
            // a gramatica atual nao define operadores.
            // case TokenBinop:
            //     switch (caracter)
            //     {
            //         case '>':
            //             newState = GreatherThan;
            //             break;
            //         case '<':
            //             newState = LessThan;
            //             break;
            //         case '=':
            //             newState = Equal;
            //             break;
            //         case '!':
            //             newState = Different;
            //             break;
            //         default:
            //             newState = GenericBinop;
            //     }
            //     break;
            case TokenIgn:
                newState = Ign;
                break;
            case TokenComment:
                newState = Comment;
                break;
            default:
                newState = Undefined;
    }

    switch (*state)
    {
        case Start:
            if (newState == Undefined)
            {
                switch(tokenType)
                {
                    case TokenID:
                        *state = Id;
                        break;
                    case TokenInt:
                        *state = Numeric;
                        break;
                    default:
                        *state = Error;
                }
            }
            else if (newState == StateEOF)
            {
                *state = StateEOF;
                return 1;
            }
            else
                *state = newState;
            return 0;

        case Id:
            if  (newState == Undefined && 
                (tokenType == TokenID || tokenType == TokenInt))
            {
                return 0;
            }
            return 1;
            
        case Comment:
            if (caracter == '\n')
            {
                return 1;
            }
            return 0;
        
        case Numeric:
            if (newState == Undefined && tokenType == TokenInt)
            {
                return 0;
            }
            return 1;
        
        // case GreatherThan:
        // case LessThan:
        // case Equal:
        // case Different:
        //     if (caracter == '=')
        //     {
        //         *state = GenericBinop;
        //         return 0;
        //     }
        //
        //     return 1;

        case StateEOF:
            *state = Error;
            return 1;
        
        case GenericBinop:
        case Markup:
        case Ign:
        case Error:
            return 1;
        default:
            fprintf(stderr, "Error: Non expected state reached -> %d\n", *state);
    }
}
