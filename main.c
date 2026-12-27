#include <stdio.h>

#include "main.h"

#include <stdlib.h>
#include <string.h>

int main(void)
{
    FILE* fp = fopen("index.mew", "r");

    char message[128] = {0};

    const section_carrier_t section_carrier = kitty(fp,EOF,message);
    if (!section_carrier.section_count && strlen(message))
        printf("Syntax Error: %s\n",message);

    for (int i = 0; i < section_carrier.section_count; i++)
    {
        printf("section %u: \n",section_carrier.sections[i].section_id);

        const word_carrier_t words = section_carrier.sections[i].word_carrier;

        for (unsigned int x = 0; x < words.word_count; x++)
        {
            printf("%d %d ",words.words[x].line,words.words[x].colum);

            switch (words.words[x].type)
            {
            case WORD_TYPE_MEOW:
                {
                    printf("MEOW %u: ",words.words[x].word);

                    for (int j = 0; j < words.words[x].length; j++)
                        printf("%d ",words.words[x].word & 1<<j ? 1 : 0);
                    break;
                }
            case WORD_TYPE_YOWL:
                {
                    printf("YOWL!");

                    break;
                }
            case WORD_TYPE_HISS:
                {
                    printf("HISS->");

                    break;
                }
            case WORD_TYPE_PURR:
                {
                    printf("PURR? %u",words.words[x].word);
                }
            default: break;
            }
            printf("\n");
        }
    }


    //
    // unsigned int callback_index = 0;
    // const int respond = cat(words,&callback_index);
    //
    // free(words.words);
    //
    // if (respond)
    // {
    //     printf("Runtime Error: %d\n",respond);
    //     printf("Callback Item: <%d> on L%uC%u\n",
    //         words.words[callback_index].type,
    //         words.words[callback_index].line,
    //         words.words[callback_index].colum
    //         );
    // }

    fclose(fp);
    return 0;
}
