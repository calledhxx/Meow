#ifndef TRANSLATOR_H
#define TRANSLATOR_H
#include <stdbool.h>

typedef struct
{
    unsigned int length;
    unsigned int word;
    unsigned int type;//1:Me[ow]+ 2:Yowl 3:Hiss
} word;
typedef struct word_carrier_s
{
    word* words;
    unsigned int count;
} word_carrier_t;


word_carrier_t stream_to_words (FILE*,int);

#endif
