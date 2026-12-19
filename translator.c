#include <stdio.h>
#include <stdlib.h>

#include "main.h"

short bit(const int c)
{
    if (c == 'w') return 0;
    if (c == 'o') return 1;
    return -1;
}

unsigned int * steam_to_words (
    FILE* fp,
    const int end_flag
    )
{

    unsigned int * result;

    int c;
    while ((c = fgetc (fp))!=EOF)
    {
        if (c == 'M')
            if (fgetc (fp) == 'e')
            {
                unsigned short path = 0;

                for (int i = 0;;i++)
                {
                    c = fgetc (fp);
                    if (c == end_flag) break;

                    if (bit(c) == -1)
                    {
                        message = "Hello World!";
                        return 0;
                    }
                    path += bit(c)<<i;
                }

                printf("%d",path);

            }else
            {
                message = "Hello World!";
                return 0;
            }
        else
        {
            message = "Hello World!";
            return 0;
        }
    }

    return result;
}
