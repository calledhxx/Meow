#ifndef CAT_H
#define  CAT_H

enum
{
    Meow_PRINT,
    Meow_REVERSE_SCAN,
    Meow_EXECUTE,
};

enum
{
    RtErr_SUCCESS,
    RtErr_HISS_PREFIX_CONFLICT,
    RtErr_STACK_OVERFLOW,
    RtErr_STACK_UNDERFLOW,
    RtErr_FILESTREAM_ERROR,
    RtErr_UNDEFINED_MEOW
};

typedef struct stack_s
{
    unsigned int * stack;
    unsigned int * esp;
    unsigned int * ebp;
} stack_t;

typedef struct state_s
{
    unsigned int hiss_prefix:1;
} state_t;

int cat(word_carrier_t,unsigned int*);

#endif
