#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"

int cat(
    const word_carrier_t words,
    unsigned int *callback_index
    )
{
    int result = 0;

    stack_t stack = {0};
    stack.stack = calloc(1048576, sizeof(unsigned int));
    stack.esp = stack.stack + 1048576 - 1;
    stack.ebp = stack.stack;

    state_t state = {0};

    for (unsigned int i = 0; i < words.word_count; i++)
    {
        word_t const word = words.words[i];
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
                        *callback_index = i;
                        return RtErr_STACK_OVERFLOW;
                    }
                    *stack.esp-- = word.word;
                    // printf("PUSHED %u\n", *(stack.esp+1));
                }
                break;
            }
            break;
        case WORD_TYPE_YOWL:
            {
                if (state.hiss_prefix)
                {
                    *callback_index = i;
                    return RtErr_HISS_PREFIX_CONFLICT;
                }

                if (stack.esp >= stack.stack + 1048576 - 1)
                {
                    *callback_index = i;
                    return RtErr_STACK_UNDERFLOW;
                }

                // printf("POP %u: USED AS COMMAND.\n", *(stack.esp+1));

                switch (*++stack.esp) //todo
                {
                case Meow_PRINT:
                    {
                        while (1)
                        {
                            if (stack.esp >= stack.stack + 1048576 - 1)
                            {
                                *callback_index = i;
                                return RtErr_STACK_UNDERFLOW;
                            }

                            // printf("POP %u: OUT.\n", *(stack.esp+1));

                            char const c = (char)*++stack.esp;


                            if (c == '\n' || c == '\0')
                            {
                                break;
                            }


                            if (fputc(c,stdout) == EOF)
                            {
                                *callback_index = i;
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
                                *callback_index = i;
                                return RtErr_FILESTREAM_ERROR;
                            }
                        line[strcspn(line, "\n")] = '\0';

                        unsigned const line_len = strlen(line);

                        for (int x = (int)line_len; x >= 0; x--)
                        {
                            if (stack.esp <= stack.stack)
                            {
                                *callback_index = i;
                                return RtErr_STACK_OVERFLOW;
                            }

                            *stack.esp--= (unsigned)line[x];
                            // printf("PUSHED %u\n", *(stack.esp+1));
                        };
                        break;
                    }
                default:
                    {
                        *callback_index = i;
                        return RtErr_UNDEFINED_MEOW;
                    }
                }

                break;
            }
            break;
        case WORD_TYPE_HISS:
            {
                if (state.hiss_prefix)
                {
                    *callback_index = i;
                    return RtErr_HISS_PREFIX_CONFLICT;
                }

                state.hiss_prefix = 1;

                break;
            }
        default: break;
        }
    }

    printf("\n\nSTACK LEFT: %lld",stack.stack + 1048576 - 1 - stack.esp);

    return result;
}
