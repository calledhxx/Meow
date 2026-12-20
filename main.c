#include <stdio.h>

#include "main.h"

#include <stdlib.h>
#include <string.h>

int main(void)
{
    FILE* fp = fopen("index.mew", "r");

    message = calloc(64,sizeof(char));

    const word_carrier_t words = stream_to_words(fp,EOF);
    if (!words.count && strlen(message))
        printf("Error: %s\n",message);

    for (int i = 0; i < words.count; i++)
    {
        printf("%d %d: %u:\n   ",i,words.words[i].type,words.words[i].length);
        for (int j = 0; j < words.words[i].length; j++)
            printf("%d ",words.words[i].word & 1<<j ? 1 : 0);
        printf("\n");
    }

    fclose(fp);
    return 0;
}
