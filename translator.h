#ifndef TRANSLATOR_H
#define TRANSLATOR_H

enum
{
    WORD_TYPE_NULL,
    WORD_TYPE_MEOW,
    WORD_TYPE_YOWL,
    WORD_TYPE_HISS
};

typedef struct
{
    unsigned int length;
    unsigned int word;
    unsigned int type;

    //for debugging
    unsigned int colum;
    unsigned int line;
} word_t;
typedef struct word_carrier_s
{
    word_t* words;
    unsigned int word_count;
    unsigned int word_size;
} word_carrier_t;


word_carrier_t stream_to_words (FILE*,int,char*);

#endif
