#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

struct hash Hash
{
    int dimensao;
    int qntElementos;
    Palavra** palavras;
}

Hash Cria_Hash()
{
    Hash* tab = malloc(sizeof(Hash));
    tab->qntElementos = 0;
    tab->dimensao = 7;
    tab->palavras = calloc(tab->dimensao,sizeof(Palavra*));

    return tab;
}

void Insere( Hash* tab,Palavra* a);
int Hash_func(Palavra* palavra)
{
    char* p = GetPalavra(palavra);
    int tam = strlen(p);
    int total = 0;
    for(int i=0;i<tam;i++)
    {
        total += palavra[i];
    }

    return total % palavra->dimensao;
}

void Redimensiona(Hash* tab)
{
    
}
void LiberaHash(Hash* tab);