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

    int commenting = 0;

    unsigned int column = 0,line = 1;

    while ((c = fgetc (fp))!=EOF)
    {
        if (c == '\n')
        {
            line++;
            column = 0;
        }
        else column++;

        if (commenting)
        {
            if (c == '\n')
                commenting = 0;
        }else if (c == '#')
            commenting = 1;
        else if (c != ' ' && c != '\n' && c != '\t' && c!= ';')
        {
            unsigned int len = 0;
            uint32_t path = 0;
            bool yowl = 0;

            if (c == 'M')
            {
                column++;
                if ((c = fgetc (fp)) == 'e')
                {
                    for (;;len++)
                    {
                        if (len>32)
                        {
                            free(result.words);
                            sprintf(message,"Take a breath please.\nL%uC%u",line,column);

                            return (word_carrier_t){0};
                        }
                        c = fgetc (fp);
                        column++;
                        const int b = bit(c);
                        if (
                            c == end_flag ||
                            c == ' ' ||
                            c == '\n' ||
                            c == '\t' ||
                            c == ';' ||
                            c == '#'
                            )
                        {
                            if (c == '\n')
                            {
                                line++;
                                column = 0;
                            }else if (c == '#')
                                commenting = 1;
                            break;
                        };
                        if (b == -1)
                        {
                            free(result.words);
                            sprintf(message,"Unexpected character.\nL%uC%u",line,column);

                            return (word_carrier_t){0};
                        }
                        path |= (uint32_t)b << len;
                    }

                    if (!len)
                    {
                        free(result.words);
                        sprintf(message,"Me...?\nL%uC%u",line,column);

                        return (word_carrier_t){0};
                    }

                    goto ED;
                }else if (c != end_flag)
                {
                    free(result.words);
                    sprintf(message,"Unexpected character. Should be e.\nL%uC%u",line,column-1);

                    return (word_carrier_t){0};
                }
            }else if (c != end_flag)
            {
                const char yowl_keyword[] = {'Y','o','w','l'};
                for (unsigned int i = 0;i < sizeof(yowl_keyword)/sizeof(char);i++)
                {
                    column++;
                    if (c == yowl_keyword[i])
                        {if (sizeof(yowl_keyword)/sizeof(char) - 1 != i) c = fgetc(fp);}
                    else
                    {
                        column-=i+1;
                        goto ER;
                    }
                }


                yowl = 1;
                goto ED;

                ER:
                free(result.words);
                sprintf(message,"Unexpected character. Should be M.\nL%uC%u",line,column);

                return (word_carrier_t){0};
            }

            ED:

            if (len || yowl)
            {
                if (result.count >= SIZE_MAX/sizeof(word))
                {
                    free(result.words);
                    sprintf(message,"Too many words.\nL%uC%u",line,column);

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
                result.words[result.count-1].length = len;
                result.words[result.count-1].word = path;
                result.words[result.count-1].yowl = yowl;
            }else
            {
                free(result.words);
                sprintf(message,"What did you said?\nL%uC%u",line,column);

                return (word_carrier_t){0};
            }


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
