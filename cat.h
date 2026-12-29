#ifndef CAT_H
#define  CAT_H

enum
{
    Meow_PRINT,
    Meow_REVERSE_SCAN,
    Meow_WRITE, //寫入寄存器。 arg1: 寄存氣代號 arg2: 值
    Meow_CALCULATE, //計算。 arg1: + - * / > < >= <= ==代號 arg2: 第一操作數 arg3: 第二操作數
    Meow_JUMP, //跳轉。 arg1: section id
    Meow_RETURN,
    Meow_IF,
    Meow_READ
};

enum
{
    RtErr_SUCCESS,
    RtErr_STACK_OVERFLOW,
    RtErr_STACK_UNDERFLOW,
    RtErr_FILESTREAM_ERROR,
    RtErr_UNDEFINED_MEOW,
    RtErr_UNDEFINED_REGISTER,
    RtErr_UNDEFINED_CALCULATE,
    RtErr_CALCULATE_ERROR,
    RtErr_SECTION_UNDEFINED,
    RtErr_NO_ENTRANCE,
    RtErr_REALLY_UNEXPECTED,
    RtErr_MEMORY_ERROR,
    RtErr_WRITE_ERROR,
    RtErr_STACK_NOT_CLEAR,
};

int cat(section_carrier_t,unsigned int*,unsigned int*);

#endif
