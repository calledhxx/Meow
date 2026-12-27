#ifndef TRANSLATOR_H
#define TRANSLATOR_H

enum
{
    WORD_TYPE_NULL,
    WORD_TYPE_MEOW,
    WORD_TYPE_YOWL,
    WORD_TYPE_HISS,
    WORD_TYPE_PURR,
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

typedef struct section_s
{
    word_carrier_t word_carrier;
    unsigned int section_id;
} section_t;

typedef struct section_carrier_s
{
    section_t* sections;
    unsigned int section_count;
    unsigned int section_size;
} section_carrier_t;

section_carrier_t kitty (FILE*,int,char*);

#endif
