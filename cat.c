#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"

static int execute(
    stack_t * const stack_ptr,
    unsigned int * const callback_index,
    const unsigned int i
    )
{
    if (stack_ptr->esp >= stack_ptr->stack + 1048576 - 1)
    {
        *callback_index = i;
        return RtErr_STACK_UNDERFLOW;
    }

    switch (*++stack_ptr->esp) //todo
    {
    case Meow_PRINT:
        {
            while (1)
            {
                if (stack_ptr->esp >= stack_ptr->stack + 1048576 - 1)
                {
                    *callback_index = i;
                    return RtErr_STACK_UNDERFLOW;
                }

                // printf("POP %u: OUT.\n", *(stack_ptr->esp+1));

                char const c = (char)*++stack_ptr->esp;


                if (c == '\n' || c == '\0')
                    break;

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
                if (stack_ptr->esp <= stack_ptr->stack)
                {
                    *callback_index = i;
                    return RtErr_STACK_OVERFLOW;
                }

                *stack_ptr->esp--= (unsigned)line[x];
                // printf("PUSHED %u\n", *(stack_ptr->esp+1));
            };
            break;
        }
    case Meow_EXECUTE:
        {
            const int r = execute(stack_ptr,callback_index,i);

            if (r)
                return r;

            break;
        }
    default:
        {
            *callback_index = i;
            return RtErr_UNDEFINED_MEOW;
        }
    }

    return RtErr_SUCCESS;
}

int cat(
    const word_carrier_t words,
    unsigned int *callback_index
    )
{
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
        case WORD_TYPE_YOWL:
            {
                if (state.hiss_prefix)
                {
                    *callback_index = i;
                    return RtErr_HISS_PREFIX_CONFLICT;
                }

                const int r = execute(&stack,callback_index,i);

                if (r)
                    return r;

                break;
            }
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

    return RtErr_SUCCESS;
}
