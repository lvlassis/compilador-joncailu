#include "include/lexic/double_buffer.h"


void load_half(DoubleBuffer *db, int half)
{
    char *dest = (half == 0) ? db->buffer : &db->buffer[BUFFER_SIZE + 1];
    size_t read_bytes = fread(dest, // Buffer destino
                                1,  // Tamanho de cada elemento
                                BUFFER_SIZE, // Quantidade de elementos a serem lidos da memória
                                db->file // Ponteiro para o arquivo
                            );
    if (read_bytes < BUFFER_SIZE)
        dest[read_bytes] = SENTINEL;
}

void db_init(DoubleBuffer *db, FILE *file)
{
    db->file = file;

    db->buffer[BUFFER_SIZE] = SENTINEL;
    db->buffer[2*BUFFER_SIZE + 1] = SENTINEL;

    db->lexeme_begin = db->buffer;
    db->forward = db->buffer;

    load_half(db, 0);
    db->next_half = 1;
}

char peek_next_char(DoubleBuffer *db)
{
    char nc = *db->forward;

    if (nc == SENTINEL)
    {
        if (db->forward == &db->buffer[BUFFER_SIZE])
        {
            // Quando chega ao fim da primeira metade, carrega a segunda
            if (db->next_half)
            {
                load_half(db, 1);
                db->next_half = 0;
            }
            return db->buffer[BUFFER_SIZE + 1];
        }
        else if (db->forward == &db->buffer[2*BUFFER_SIZE + 1])
        {
            // Quando chega ao fim da segunda metade, carrega a primeira
            if (!db->next_half)
            {
                load_half(db, 0);
                db->next_half = 1;
            }
            return db->buffer[0];
        }
        else
        {
            // Se o stream finalizou antes do fim do buffer, significa que o arquivo acabou
            return SENTINEL;
        }
    }

    return *(db->forward + 1);
}

char get_char(DoubleBuffer *db)
{
    return *db->forward;
}

void retract(DoubleBuffer *db)
{
    char *fw = db->forward;
    if (fw == db->buffer)
        db->forward = &db->buffer[2*BUFFER_SIZE];
    else if (fw == &db->buffer[BUFFER_SIZE + 1])
        db->forward = &db->buffer[BUFFER_SIZE - 1];
    else
        db->forward--;
}

void advance(DoubleBuffer *db)
{
    char c = *db->forward;
    if (c == SENTINEL)
    {
        if (db->forward == &db->buffer[BUFFER_SIZE])
        {
            // Quando chega ao fim da primeira metade, carrega a segunda
            if (db->next_half)
            {
                load_half(db, 1);
                db->next_half = 0;
            }
            db->forward = &db->buffer[BUFFER_SIZE + 1];
        }
        else if (db->forward == &db->buffer[2*BUFFER_SIZE + 1])
        {
            // Quando chega ao fim da segunda metade, carrega a primeira
            if (!db->next_half)
            {
                load_half(db, 0);
                db->next_half = 1;
            }
            db->forward = db->buffer;
        }
    }
    else
        db->forward++;
}

void *extract_lexeme(DoubleBuffer *db, char *charOut)
{
    char *p = db->lexeme_begin;
    size_t index = 0;

    while(p != db->forward)
    {
        //printf("p+1: %p, forward: %p\n", p+1, db->forward);
        if (p == &db->buffer[BUFFER_SIZE])
        {
            p++;
            continue;
        }
        if (p == &db->buffer[2*BUFFER_SIZE + 1])
        {
            p = db->buffer;
            continue;
        }

        charOut[index++] = *p++;
    }

    charOut[index] = '\0';
    db->lexeme_begin = db->forward;
}

int get_lexeme_lenght(DoubleBuffer *db)
{
    return db->forward - db->lexeme_begin;
}