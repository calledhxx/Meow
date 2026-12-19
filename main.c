#include <stdio.h>

#include "main.h"

int main(void)
{
    FILE* fp = fopen("index.mew", "r");

    unsigned int * words = steam_to_words(fp,EOF);
    if (!words)
        printf("Error: %s\n",message);

    fclose(fp);
    return 0;
}
