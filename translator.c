#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"

int bit(const int c)
{
    if (c == 'w') return 0;
    if (c == 'o') return 1;
    return -1;
}

section_carrier_t stream_to_words (
    FILE* fp,
    const int end_flag,
    char* message
    )
{
    section_carrier_t result = {0};

    int c;

    int commenting = 0;

    int purr = 0;
    int purring = 0;

    unsigned int column = 0,line = 1,column_start = 0,line_start = 0;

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
                column_start = column;
                line_start = line;

                column++;
                if ((c = fgetc (fp)) == 'e')
                {
                    for (;;len++)
                    {
                        if (len>32)
                        {
                            sprintf(message,"Take a breath please.\nL%uC%u",line,column);
                            goto ERROR;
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
                            sprintf(message,"Unexpected character.\nL%uC%u",line,column);
                            goto ERROR;
                        }
                        path |= (uint32_t)b << len;
                    }

                    if (!len)
                    {
                        sprintf(message,"Me...?\nL%uC%u",line,column);
                        goto ERROR;
                    }

                    type = WORD_TYPE_MEOW;
                    goto ED;
                }else if (c != end_flag)
                {
                    sprintf(message,"Unexpected character.\nL%uC%u",line,column-1);
                    goto ERROR;

                }
            }else if (c != end_flag)
            {
                if (c == 'Y' || c == 'H' || c == 'P')
                {
                    column_start = column;
                    line_start = line;

                    char keyword[4];
                    switch (c)
                    {
                    case 'Y':
                        {
                            memcpy(keyword,(char[4]){'o','w','l',3},4);
                            type = WORD_TYPE_YOWL;

                            break;
                        }
                    case 'H':
                        {
                            memcpy(keyword,(char[4]){'i','s','s',3},4);
                            type = WORD_TYPE_HISS;

                            break;
                        }
                    case 'P':
                        {
                            memcpy(keyword,(char[4]){'u','r','r',3},4);
                            purr = 1;
                            purring = 0;

                            break;
                        }
                    default:
                        {
                            sprintf(message,"Really unexpected.\nL%uC%u",line,column);
                            goto ERROR;
                        }
                    }

                    for (unsigned int i = 0;i < 4;i++)
                    {
                        c = fgetc(fp);
                        column++;

                        if (keyword[i] == 3)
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
                                goto ER;
                            }
                        }else if (c != keyword[i])
                        {
                            column-=i+1;
                            goto ER;
                        }
                    }
                }

                goto ED;

                ER:

                sprintf(message,"Unexpected character.\nL%uC%u",line,column);
                goto ERROR;
            }

            ED:

            if (purr && type == WORD_TYPE_NULL)
                continue;

            if (len || type)
            {
                if (purr)
                {
                    if (type == WORD_TYPE_MEOW)
                    {
                        purr = 0;
                        purring = 1;
                        type = WORD_TYPE_PURR;

                        ++result.section_count;
                        section_t * temp = (section_t*)realloc(result.sections,sizeof(section_t) * result.section_count);
                        if (!temp)
                        {
                            sprintf(message,"Memory allocation error.");
                            goto ERROR;

                        }
                        result.sections = temp;

                        printf("new\n");

                        result.sections[result.section_count - 1].section_id = path;
                        result.sections[result.section_count - 1].word_carrier = (word_carrier_t){0};

                    }else
                    {
                        sprintf(message,"Unexpected.\nL%uC%u",line,column);
                        goto ERROR;
                    }
                }

                if (!purring)
                {
                    sprintf(message,"Why no section.\nL%uC%u",line,column);
                    goto ERROR;
                }

                ++result.sections[result.section_count - 1].word_carrier.word_count;

                if (result.sections[result.section_count - 1].word_carrier.word_count >= result.sections[result.section_count - 1].word_carrier.word_size)
                {
                    if (result.sections[result.section_count - 1].word_carrier.word_size >= SIZE_MAX/sizeof(word_t))
                    {
                        sprintf(message,"Too many words.\nL%uC%u",line,column);
                        goto ERROR;
                    }

                    result.sections[result.section_count - 1].word_carrier.word_size = result.sections[result.section_count - 1].word_carrier.word_size ? result.sections[result.section_count - 1].word_carrier.word_size<<1 : 1;
                    word_t* temp = realloc(result.sections[result.section_count - 1].word_carrier.words,sizeof(word_t)*result.sections[result.section_count - 1].word_carrier.word_size);
                    if (!temp)
                    {
                        sprintf(message,"Memory allocation error.");
                        goto ERROR;
                    }
                    result.sections[result.section_count - 1].word_carrier.words = temp;
                }

                result.sections[result.section_count - 1].word_carrier.words[result.sections[result.section_count - 1].word_carrier.word_count-1].length = len;
                result.sections[result.section_count - 1].word_carrier.words[result.sections[result.section_count - 1].word_carrier.word_count-1].word = path;
                result.sections[result.section_count - 1].word_carrier.words[result.sections[result.section_count - 1].word_carrier.word_count-1].type = type;
                result.sections[result.section_count - 1].word_carrier.words[result.sections[result.section_count - 1].word_carrier.word_count-1].colum = column_start;
                result.sections[result.section_count - 1].word_carrier.words[result.sections[result.section_count - 1].word_carrier.word_count-1].line = line_start;
            }else
            {
                sprintf(message,"What did you said?\nL%uC%u",line,column);
                goto ERROR;
            }


        }
    }

    if (purr)
    {
        sprintf(message,"It's uncomfortable.\nL%uC%u",line,column);
        goto ERROR;

    }

    if (ferror(fp))
    {
        sprintf(message,"Stream read error.");
        goto ERROR;
    }

    return result;

    ERROR:
    for (int i = 0; i < result.section_count; i++)
        free(result.sections[i].word_carrier.words);
    free(result.sections);
    return (section_carrier_t){0};
}
