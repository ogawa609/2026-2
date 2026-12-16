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

int SomaCaract(char* p)
{
    int i = 0;
    int total = 0;

    while(1)
    {
        if(p[i] != '\0')
        {

            total += p[i];
            i++;
        }
        else
            break;
    }
}

int ContaLista(Palavra* p)
{
    int total = 0;

    if(p != NULL)
    {
        while(1)
        {
            if(p==NULL)
                break;
            
            total++;

            p = p->prox;
        }
    }

    return total;
}

Palavra* GetLista(Palavra* p)
{
    return p->prox;
}

int compara(const void *p1, const void *p2)
{
    Palavra* a1 = *(Palavra**)p1;
    Palavra* a2 = *(Palavra**)p2;

    int r = strcmp(a1->palavra,a2->palavra);

    if(r>0)
        return 1;
    else if(r<0)
        return -1;
    
    return 0;

}