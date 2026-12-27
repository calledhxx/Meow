#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"

#define AX registers[0]
#define BX registers[1]
#define CX registers[2]
#define DX registers[3]

static stack_t stack = {0};
static unsigned int registers[4] = {0};

static int execute(
    unsigned int * const callback_section_index,
    unsigned int * const callback_word_index,
    const unsigned int i
    )
{
    if (stack.esp >= stack.stack + 1048576 - 1)
    {
        *callback_word_index = i;
        return RtErr_STACK_UNDERFLOW;
    }

    switch (*++stack.esp) //todo
    {
    case Meow_PRINT:
        {
            while (1)
            {
                if (stack.esp >= stack.stack + 1048576 - 1)
                {
                    *callback_word_index = i;
                    return RtErr_STACK_UNDERFLOW;
                }

                // printf("POP %u: OUT.\n", *(stack.esp+1));

                char const c = (char)*++stack.esp;


                if (c == '\n' || c == '\0')
                    break;

                if (fputc(c,stdout) == EOF)
                {
                    *callback_word_index = i;
                    return RtErr_FILESTREAM_ERROR;
                }
            };
            break;
        }
    case Meow_REVERSE_SCAN:
        {
            char line[512] = {0};
            if (!fgets(line, sizeof(line), stdin))
                if (ferror(stdin))
                {
                    *callback_word_index = i;
                    return RtErr_FILESTREAM_ERROR;
                }
            line[strcspn(line, "\n")] = '\0';

            unsigned const line_len = strlen(line);

            for (int x = (int)line_len; x >= 0; x--)
            {
                if (stack.esp <= stack.stack)
                {
                    *callback_word_index = i;
                    return RtErr_STACK_OVERFLOW;
                }

                *stack.esp--= (unsigned)line[x];
                // printf("PUSHED %u\n", *(stack.esp+1));
            };
            break;
        }
    case Meow_WRITE:
        {
            if (stack.esp + 1 >= stack.stack + 1048576 - 1)
            {
                *callback_word_index = i;
                return RtErr_STACK_UNDERFLOW;
            }

            unsigned int const reg = *++stack.esp;
            unsigned int const value = *++stack.esp;

            if (1>reg || reg>4)
            {
                *callback_word_index = i;
                return RtErr_UNDEFINED_REGISTER;
            }

            registers[reg-1] = value;

            break;
        }
    case Meow_CALCULATE:
        {
            if (stack.esp + 2 >= stack.stack + 1048576 - 1)
            {
                *callback_word_index = i;
                return RtErr_STACK_UNDERFLOW;
            }

            unsigned int const cal = *++stack.esp;
            int const value1 = (int)*++stack.esp;
            int const value2 = (int)*++stack.esp;

            int r;

            if (stack.esp <= stack.stack)
            {
                *callback_word_index = i;
                return RtErr_STACK_OVERFLOW;
            }

            switch (cal)
            {
            case 1:
                {
                    r = value1 + value2;
                    break;
                }
            case 2:
                {
                    r = value1 - value2;
                    break;
                }
            case 3:
                {
                    r = value1 * value2;
                    break;
                }
            case 4:
                {
                    if (value2 == 0)
                    {
                        *callback_word_index = i;
                        return RtErr_CALCULATE_ERROR;
                    }
                    r = value1 / value2;
                    break;
                }
            case 5:
                {
                    r = value1 > value2;
                    break;
                }
            case 6:
                {
                    r = value1 < value2;
                    break;
                }
            case 7:
                {
                    r = value1 >= value2;
                    break;
                }
            case 8:
                {
                    r = value1 <= value2;
                    break;
                }
            case 9:
                {
                    r = value1 == value2;
                    break;
                }
            default:
                {
                    *callback_word_index = i;
                    return RtErr_UNDEFINED_CALCULATE;
                }
            }

            printf("result: %d\n",r);

            *stack.esp--= r;
            break;
        }
    default:
        {
            *callback_word_index = i;
            return RtErr_UNDEFINED_MEOW;
        }
    }

    return RtErr_SUCCESS;
}

int cat(
    const section_carrier_t section_carrier,
    unsigned int * const callback_section_index,
    unsigned int * const callback_word_index
    )
{
    stack.stack = calloc(1048576, sizeof(unsigned int));
    stack.esp = stack.stack + 1048576 - 1;
    stack.ebp = stack.stack;

    state_t state = {0};
    
    section_t main_section = {0};
    
    for (int index = 0; index < section_carrier.section_count; index++)
        if (section_carrier.sections[index].section_id == 1)
        {
            *callback_section_index = index;
            main_section = section_carrier.sections[index];
        }

    
    for (unsigned int i = 0; i < main_section.word_carrier.word_count; i++)
    {
        word_t const word = main_section.word_carrier.words[i];
        switch (word.type)
        {
        case WORD_TYPE_MEOW:
            {
                if (state.hiss_prefix)
                {

                }else
                {
                    if (stack.esp <= stack.stack)
                    {
                        *callback_word_index = i;
                        return RtErr_STACK_OVERFLOW;
                    }
                    *stack.esp-- = word.word;
                    // printf("PUSHED %u\n", *(stack.esp+1));
                }
                break;
            }
        case WORD_TYPE_YOWL:
            {
                if (state.hiss_prefix)
                {
                    *callback_word_index = i;
                    return RtErr_HISS_PREFIX_CONFLICT;
                }

                const int r = execute(callback_section_index,callback_word_index,i);

                if (r)
                    return r;

                break;
            }
        case WORD_TYPE_HISS:
            {
                if (state.hiss_prefix)
                {
                    *callback_word_index = i;
                    return RtErr_HISS_PREFIX_CONFLICT;
                }

                state.hiss_prefix = 1;

                break;
            }
        default: break;
        }
    }

    printf("\n\nSTACK LEFT: %lld",(long long)(stack.stack + 1048576 - 1 - stack.esp));

    free(stack.stack);

    return RtErr_SUCCESS;
}
