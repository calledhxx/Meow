#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "main.h"

int bit(const int c)
{
    if (c == 'w') return 0;
    if (c == 'o') return 1;
    return -1;
}

word_carrier_t stream_to_words (
    FILE* fp,
    const int end_flag
    )
{
    word_carrier_t result = {0};

    int c;

    while ((c = fgetc (fp))!=EOF)
        if (c != ' ' && c != '\n' && c != '\t')
        {
            unsigned int len = 0;

            if (c == 'M')
            {
                if ((c = fgetc (fp)) == 'e')
                {
                    uint32_t path = 0;

                    for (;len<32;len++)
                    {
                        c = fgetc (fp);
                        const int b = bit(c);
                        if (
                            c == end_flag ||
                            c == ' ' ||
                            c == '\n' ||
                            c == '\t'
                            ) break;
                        if (b == -1)
                        {
                            free(result.words);
                            message = "Unexpected character.";
                            return (word_carrier_t){0};
                        }
                        path |= (uint32_t)b << (31-len);
                    }

                    if (sizeof(word)*result.count >= SIZE_MAX)
                    {
                        free(result.words);
                        message = "Too many words.";
                        return (word_carrier_t){0};
                    }

                    if (!len)
                    {
                        free(result.words);
                        message = "Me...?";
                        return (word_carrier_t){0};
                    }

                    ++result.count;
                    word* temp = realloc(result.words,sizeof(word)*result.count);
                    if (!temp)
                    {
                        free(result.words);
                        message = "Memory allocation error.";
                        return (word_carrier_t){0};
                    }
                    result.words = temp;
                    result.words[result.count-1] = path;
                }else if (c != end_flag)
                {
                    free(result.words);
                    message = "Unexpected character. Should be e";
                    return (word_carrier_t){0};
                }
            }
            else if (c != end_flag)
            {
                free(result.words);
                message = "Unexpected character. Should be M";
                return (word_carrier_t){0};
            }
            if (!len)
            {
                free(result.words);
                message = "What did you said?";
                return (word_carrier_t){0};
            }
        }

    if (ferror(fp))
    {
        free(result.words);
        message = "Stream read error.";
        return (word_carrier_t){0};
    }

    return result;
}
