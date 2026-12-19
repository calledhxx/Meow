#ifndef TRANSLATOR_H
#define TRANSLATOR_H

typedef unsigned int word;
typedef struct word_carrier_s
{
    word* words;
    unsigned int count;
} word_carrier_t;


word_carrier_t stream_to_words (FILE*,int);

#endif
