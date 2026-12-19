#include <stdio.h>

#include "main.h"

int main(void)
{
    FILE* fp = fopen("index.mew", "r");

    const word_carrier_t words = stream_to_words(fp,EOF);
    if (!words.count && message)
        printf("Error: %s\n",message);

    for (int i = 0; i < words.count; i++)
        printf("%d: %u\n",i,words.words[i]);

    fclose(fp);
    return 0;
}
