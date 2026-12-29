#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"

#define AX registers[0] //A暫存
#define BX registers[1] //B暫存
#define CX registers[2] //C暫存
#define DX registers[3] //D暫存
#define CO registers[4] //Current Offset暫存
#define SI registers[5] //Section Index暫存 有+1
#define SO registers[6] //Stack Offset暫存
#define SBO registers[7] //Stack Base Offset暫存

#define SP (stack + SO)
#define BP (stack + SBO)

static unsigned int * stack;
static unsigned int registers[8] = {0};
static section_carrier_t section_carrier = {0};

static int execute()
{
    if (SP >= BP)
        return RtErr_STACK_UNDERFLOW;

    ++SO;
    switch (*SP) //todo
    {
    case Meow_PRINT:
        {
            while (1)
            {
                if (SP >= BP)
                    return RtErr_STACK_UNDERFLOW;


                ++SO;
                char const c = (char)*SP;
                // printf("POP %u: OUT.\n", *SP);

                if (c == '\0')
                    break;

                if (fputc(c,stdout) == EOF)
                    return RtErr_FILESTREAM_ERROR;
            };
            break;
        }
    case Meow_REVERSE_SCAN:
        {
            char line[512] = {0};
            if (!fgets(line, sizeof(line), stdin))
                if (ferror(stdin))
                    return RtErr_FILESTREAM_ERROR;
            line[strcspn(line, "\n")] = '\0';

            unsigned const line_len = strlen(line);

            for (int x = (int)line_len; x >= 0; x--)
            {
                if (SP <= stack)
                    return RtErr_STACK_OVERFLOW;

                *SP = (unsigned)line[x];
                // printf("PUSHED %u\n", *SP);
                --SO;

            };
            break;
        }
    case Meow_WRITE:
        {
            if (SP + 1 >= BP)
                return RtErr_STACK_UNDERFLOW;

            ++SO;
            unsigned int const reg = *SP;
            ++SO;
            unsigned int const value = *SP;

            switch (reg)
            {
            case 1: //AX
            case 2: //BX
            case 3: //CX
            case 4: //DX
                {
                    break;
                }
            case 5: //CO
                {
                    if (section_carrier.sections[SI-1].word_carrier.word_count <= value)
                        return RtErr_WRITE_ERROR;

                    break;
                }
            case 6: //SI
                {
                    if (section_carrier.section_count <= value-1)
                        return RtErr_WRITE_ERROR;

                    break;
                }
            case 7: //SO
                {
                    if (value > 1048576 - 1)
                        return RtErr_WRITE_ERROR;


                    break;
                }
            case 8: //SBO
                {
                    if (value > 1048576 - 1)
                        return RtErr_WRITE_ERROR;

                    break;
                }
            default:
                {
                    return RtErr_UNDEFINED_REGISTER;
                }
            }

            registers[reg-1] = value;

            break;
        }
    case Meow_CALCULATE:
        {
            if (SP + 2>= BP)
                return RtErr_STACK_UNDERFLOW;

            ++SO;
            unsigned int const cal = *SP;
            ++SO;
            int const value1 = (int)*SP;
            ++SO;
            int const value2 = (int)*SP;

            int r;

            if (SP <= stack)
                return RtErr_STACK_OVERFLOW;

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
                        return RtErr_CALCULATE_ERROR;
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
                    return RtErr_UNDEFINED_CALCULATE;
            }

            // printf("result: %d\n",r);

            *SP = r;
            --SO;

            break;
        }
    case Meow_JUMP:
        {
            if (SP >= BP)
                return RtErr_STACK_UNDERFLOW;

            ++SO;
            unsigned int const id = *SP;

            if (SP - 2 <= stack)
                return RtErr_STACK_OVERFLOW;

            *SP = SI;
            --SO;

            *SP = CO;
            --SO;

            *SP = SBO;
            --SO;

            SBO = SO;

            unsigned int new_index = 0;

            for (int index = 0;index < section_carrier.section_count; index++)
                if (section_carrier.sections[index].section_id == id)
                    new_index = index+1;

            if (!new_index)
                return RtErr_SECTION_UNDEFINED;

            SI = new_index;

            CO = -1;

            break;
        }
    case Meow_RETURN:
        {
            if (SO != SBO)
                return RtErr_STACK_UNDERFLOW;

            if (SO + 2 >= 1048576 - 1)
                return RtErr_STACK_NOT_CLEAR;

            ++SO;
            unsigned int const retSBO = *SP;
            ++SO;
            unsigned int const retCO = *SP;
            ++SO;
            unsigned int const retSI = *SP;

            SBO = retSBO;
            CO = retCO;
            SI = retSI;

            break;
        }
    case Meow_IF:
        {
            if (SO + 2 >= 1048576 - 1)
                return RtErr_STACK_UNDERFLOW;

            ++SO;
            unsigned int const else_section_id = *SP;
            ++SO;
            unsigned int const then_section_id = *SP;
            ++SO;
            unsigned int const compare = *SP;

            if (compare || else_section_id)
            {
                if (SP - 2 <= stack)
                    return RtErr_STACK_OVERFLOW;

                *SP = SI;
                --SO;

                *SP = CO;
                --SO;

                *SP = SBO;
                --SO;

                SBO = SO;

                unsigned int new_index = 0;

                for (int index = 0;index < section_carrier.section_count; index++)
                    if (section_carrier.sections[index].section_id == (compare ? then_section_id : else_section_id))
                        new_index = index+1;

                if (!new_index)
                    return RtErr_SECTION_UNDEFINED;

                SI = new_index;

                CO = -1;
            }

            break;
        }
    case Meow_READ:
        {
            if (SP >= BP)
                return RtErr_STACK_UNDERFLOW;

            ++SO;
            unsigned int const reg = *SP;

            if (1>reg || reg>8) //通通開放 我不管了
                return RtErr_UNDEFINED_REGISTER;

            if (SP <= stack)
                return RtErr_STACK_OVERFLOW;

            *SP = registers[reg-1];
            --SO;

            break;
        }

    default:
            return RtErr_UNDEFINED_MEOW;

    }

    return RtErr_SUCCESS;
}

int cat(
    const section_carrier_t section_carrier_cp,
    unsigned int * const callback_section_index,
    unsigned int * const callback_word_index
    )
{
    section_carrier = section_carrier_cp;

    stack = calloc(1048576, sizeof(unsigned int));
    if (!stack)
    {
        *callback_section_index = 0;
        *callback_word_index = 0;
        return RtErr_MEMORY_ERROR;
    }

    for (int i = 0; i < sizeof(registers)/sizeof(unsigned int); i++)
        registers[i] = 0;

    SO = 1048576 - 1;
    SBO = SO;

    SI = 0;
    CO = 0;

    for (int index = 0;index < section_carrier.section_count; index++)
        if (section_carrier.sections[index].section_id == 1)
            SI = index+1;

    if (!SI)
    {
        *callback_section_index = 0;
        *callback_word_index = 0;
        free(stack);
        return RtErr_NO_ENTRANCE;
    }

    for (;CO < section_carrier.sections[SI-1].word_carrier.word_count;CO++)
    {
        word_t const word = section_carrier.sections[SI-1].word_carrier.words[CO];
        switch (word.type)
        {
        case WORD_TYPE_MEOW:
            {
                if (SP <= stack)
                {
                    *callback_section_index = SI-1;
                    *callback_word_index = CO;
                    free(stack);
                    return RtErr_STACK_OVERFLOW;
                }
                *SP = word.word;
                --SO;
                // printf("PUSHED %u\n", *(stack.esp+1));
                break;
            }
        case WORD_TYPE_YOWL:
            {
                const int r = execute();

                if (r)
                {
                    *callback_section_index = SI-1;
                    *callback_word_index = CO;
                    free(stack);
                    return r;
                }

                break;
            }
        case WORD_TYPE_HISS:
            {
                free(stack);
                stack = calloc(1048576, sizeof(unsigned int));
                if (!stack)
                {
                    *callback_section_index = SI-1;
                    *callback_word_index = CO;
                    return RtErr_MEMORY_ERROR;
                }
                SO = 1048576 - 1;
                SBO = SO;

                break;
            }
        default:
            {
                *callback_section_index = SI-1;
                *callback_word_index = CO;
                free(stack);
                return RtErr_REALLY_UNEXPECTED;
            };
        }
    }

    printf("\n\nSTACK LEFT: %lld",(long long)(1048576 - 1 - SO));

    free(stack);

    return RtErr_SUCCESS;

}
