#include <stdio.h>

#include "main.h"

#include <stdlib.h>
#include <string.h>

int main(const int argc, char *argv[])
{
    FILE* fp = 0;

    if (argc == 2)
        fp = fopen(argv[1], "r");
    else
    {
        printf("Please enter mew file.\n");
        return 1;
    }

    if (!fp)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    char message[128] = {0};

    const section_carrier_t section_carrier = kitty(fp,EOF,message);
    if (!section_carrier.section_count && strlen(message))
    {
        printf("Syntax Error: %s\n",message);
        return 1;
    }

    unsigned int callback_section_index = 0;
    unsigned int callback_word_index = 0;
    const int respond = cat(section_carrier,&callback_section_index,&callback_word_index);

    if (respond)
    {
        printf("Runtime Error: %d\n",respond);

        if (callback_section_index < section_carrier.section_count && callback_word_index < section_carrier.sections[callback_section_index].word_carrier.word_count)
        {
            const word_t word = section_carrier.sections[callback_section_index].word_carrier.words[callback_word_index];
            printf("Callback Item: <%d> on L%uC%u\n",
                word.type,
                word.line,
                word.colum
                );
        }

        return 1;
    }

    for (int i = 0; i < section_carrier.section_count; i++)
        free(section_carrier.sections[i].word_carrier.words);
    free(section_carrier.sections);

    fclose(fp);
    return 0;
}
