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
                    printf("PUSHED %u\n", *(stack.esp+1));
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

                printf("POP %u: USED AS KEYWORD.\n", *(stack.esp+1));

                switch (*++stack.esp) //todo
                {
                    case 0:
                        {
                            printf("Hello?\n");
                            break;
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

    return result;
}
