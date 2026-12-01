#ifndef CIRCULAR_BUFFER
#define CIRCULAR_BUFFER
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 4096 //bytes
#define SENTINEL '\0'

typedef struct {
    FILE *file;
    char buffer[2*BUFFER_SIZE + 2];
    char *lexeme_begin;
    char *forward;
    int next_half; // Next half to update
} DoubleBuffer;

void load_half(DoubleBuffer *db, int half);
void db_init(DoubleBuffer *db, FILE *file);
char peek_next_char(DoubleBuffer *db);
char get_char(DoubleBuffer *db);
void retract(DoubleBuffer *db);
void advance(DoubleBuffer *db);
void *extract_lexeme(DoubleBuffer *db, char *charOut);
int get_lexeme_lenght(DoubleBuffer *db);

#endif