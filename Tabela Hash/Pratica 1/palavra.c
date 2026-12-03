#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "palavra.h"


struct palavra 
{
    char* palavra;
    int frequencia;

    Palavra* prox;
};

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
    if(p != NULL)
    {
        while(1)
        {
            if(p == NULL)
                break;

            Palavra* proximo = p->prox;
            free(p->palavra);
            free(p);

            p = proximo;
            
        }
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
}

Palavra* BuscaPalavra(Palavra* p, char* chave)
{
    while(1)
    {
        if(p != NULL)
        {
            if(strcmp(p->palavra,chave)==0)
                return p;
            
            p = p->prox;
        }

        else
            break;
    }

    return NULL;
}

int SomaCaract(Palavra* p)
{
    int i = 0;
    int total = 0;

    while(1)
    {
        if(p->palavra[i] != '/0')
        {

            total += p->palavra[i];
            i++;
        }
        else
            break;
    }
}