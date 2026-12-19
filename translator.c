#include <stdio.h>
#include <stdlib.h>

#include "main.h"

int bit(const int c)
{
    if (c == 'w') return 0;
    if (c == 'o') return 1;
    return -1;
}

word_carrier_t steam_to_words (
    FILE* fp,
    const int end_flag
    )
{
    word_carrier_t result = {0};

    int c;

    while ((c = fgetc (fp))!=EOF)
        if (c != ' ' && c != '\n' && c != '\t')
        {
            int matched = 0;

            if (c == 'M')
            {
                if ((c = fgetc (fp)) == 'e')
                {
                    unsigned int path = 0;

                    for (unsigned int i = 0;i<32;i++)
                    {
                        c = fgetc (fp);
                        if (c == end_flag) break;
                        matched = 1;

                        if (bit(c) == -1)
                        {
                            message = "Unexpected character.";
                            return (word_carrier_t){0};
                        }
                        path += bit(c)<<i;
                    }

                    ++result.count;
                    result.words = realloc(result.words,sizeof(word)*result.count);
                    if (!result.words)
                    {
                        message = "Memory allocation error.";
                        return (word_carrier_t){0};
                    }
                    result.words[result.count-1] = path;
                }else if (c != end_flag)
                {
                    message = "Unexpected character. Should be e";
                    return (word_carrier_t){0};
                }
            }
            else if (c != end_flag)
            {
                if (c == end_flag) break;
                message = "Unexpected character. Should be M";
                return (word_carrier_t){0};
            }

            if (!matched)
            {
                message = "What did you said?";
                return (word_carrier_t){0};
            }
        }

    return result;
}
