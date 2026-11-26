#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "palavra.h"


struct palavra Palavra
{
    char* palavra;
    int frequencia;

    Palavra* prox;
}

Palavra* CriaPalavra(char* palavra)
{
    Palavra* p = malloc(sizeof(Palavra));
    p->palavra = strdup(palavra);
    p->frequencia = 1;
    p->prox = NULL;

    return p;
}
void LiberaPalavra(Palavra* p)
{
    while(1)
    {
        if(p == NULL)
            break;

        Palavra* prox = p->prox;
        free(p->palavra);
        free(p);
        p = prox;
    }
}

void IncrementaPalavra(Palavra* p)
{
    p->frequencia++;
}

int GetFrequenciaPalavra(Palavra* p)
{
    return p->frequencia;
}

char* GetPalavra(Palavra* p)
{
    return p->palavra;
}

void ImprimirPalavra(Palavra* p)
{
    printf("%s %d\n",p->palavra,p->frequencia);
}
void EncadeiaPalavra(Palavra* ini, Palavra* nova)
{
    Palavra* prox = ini->prox;
    while(1)
    {
    
        if(prox == NULL)
        {
             ini->prox = nova;
             return;
        }
             
        
        prox = prox->prox;
        
    }
}Palavra* prox = ini->prox;