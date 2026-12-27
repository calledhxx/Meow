#ifndef CAT_H
#define  CAT_H

enum
{
    Meow_PRINT,
    Meow_REVERSE_SCAN,
    Meow_WRITE, //寫入寄存器。 arg1: 寄存氣代號 arg2: 值
    Meow_CALCULATE, //計算。 arg1: + - * / > < >= <= ==代號 arg2: 第一操作數 arg3: 第二操作數
};

enum
{
    RtErr_SUCCESS,
    RtErr_HISS_PREFIX_CONFLICT,
    RtErr_STACK_OVERFLOW,
    RtErr_STACK_UNDERFLOW,
    RtErr_FILESTREAM_ERROR,
    RtErr_UNDEFINED_MEOW,
    RtErr_UNDEFINED_REGISTER,
    RtErr_UNDEFINED_CALCULATE,
    RtErr_CALCULATE_ERROR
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

int cat(section_carrier_t,unsigned int*,unsigned int*);

#endif
