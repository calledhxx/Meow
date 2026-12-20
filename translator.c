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
            unsigned int type = 0;//1:Me[ow]+ 2:Yowl 3:Hiss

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

                    type = 1;
                    goto ED;
                }else if (c != end_flag)
                {
                    free(result.words);
                    sprintf(message,"Unexpected character.\nL%uC%u",line,column-1);

                    return (word_carrier_t){0};
                }
            }else if (c != end_flag)
            {
                if (c == 'Y')
                {
                    const char owl_keyword[] = {'o','w','l',3};
                    for (unsigned int i = 0;i < sizeof(owl_keyword)/sizeof(char);i++)
                    {
                        c = fgetc(fp);
                        column++;

                        if (owl_keyword[i] == 3)
                        {
                            if (c == '\n')
                            {
                                line++;
                                column = 0;
                            }

                            if (c == '#')
                                commenting = 1;

                            if (
                                c!='\n' &&
                                c != ' ' &&
                                c != '\t' &&
                                c != ';' &&
                                c != '#' &&
                                c != end_flag)
                            {
                                column-=i+1;
                                goto ER;
                            }
                        }else if (c != owl_keyword[i])
                        {
                            column-=i+1;
                            goto ER;
                        }
                    }

                    type = 2;
                }else if (c == 'H')
                {
                    const char iss_keyword[] = {'i','s','s',3};
                    for (unsigned int i = 0;i < sizeof(iss_keyword)/sizeof(char);i++)
                    {
                        c = fgetc(fp);
                        column++;

                        if (iss_keyword[i] == 3)
                        {
                            if (c == '\n')
                            {
                                line++;
                                column = 0;
                            }

                            if (c == '#')
                                commenting = 1;

                            if (
                                c!='\n' &&
                                c != ' ' &&
                                c != '\t' &&
                                c != ';' &&
                                c != '#' &&
                                c != end_flag)
                            {
                                column-=i+1;
                                goto ER;
                            }
                        }else if (c != iss_keyword[i])
                        {
                            column-=i+1;
                            goto ER;
                        }
                    }

                    type = 3;
                }
                goto ED;


                ER:
                free(result.words);
                sprintf(message,"Unexpected character.\nL%uC%u",line,column);

                return (word_carrier_t){0};
            }

            ED:

            if (len || type)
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
                    sprintf(message,"Memory allocation error.");


                    return (word_carrier_t){0};
                }
                result.words = temp;
                result.words[result.count-1].length = len;
                result.words[result.count-1].word = path;
                result.words[result.count-1].type = type;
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
        sprintf(message,"Stream read error.");
        return (word_carrier_t){0};
    }

    return result;
}
