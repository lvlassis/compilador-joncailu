#ifndef AUTOMATON_DEFINITION
#define AUTOMATON_DEFINITION
typedef enum {
    Start,
    Id,
    Comment,
    Numeric,
    // GreatherThan, LessThan, Equal e Different comentados:
    // a gramatica atual nao define tokens de comparacao (>, <, >=, !=, ==).
    // GreatherThan,
    // LessThan,
    // Equal,
    // Different,
    Error,
    StateEOF,
    GenericBinop,
    Markup,
    Ign,
    Undefined
} StateType;

int handle_state_transition(StateType *state, char caracter);
#endif