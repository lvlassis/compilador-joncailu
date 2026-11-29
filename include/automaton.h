#ifndef AUTOMATON_DEFINITION
#define AUTOMATON_DEFINITION
typedef enum {
    Start,
    Id,
    Comment,
    Numeric,
    GreatherThan,
    LessThan,
    Equal,
    Different,
    Error,
    StateEOF,
    GenericBinop,
    Markup,
    Ign,
    Undefined
} StateType;

int handle_state_transition(StateType *state, char caracter);
#endif