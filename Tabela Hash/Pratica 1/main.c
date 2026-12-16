#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"
#include "palavra.h"

int main()
{
    tHash* tab = CriaHash();

    char palavra[151];

    while(1)
    {
        scanf("%s",palavra);

        if(strcmp(palavra,"-1")==0)
            break;

        InsereHash(tab,palavra);

    }

    Imprime(tab);
    LiberaHash(tab);

    return 0;
}