#include <stdio.h>
#include "palavra.h"

struct palavra 
{
    char* palavra;
    int frequencia;
};

Palavra* CriaPalavra(char* palavra)
{
    Palavra* p = malloc(sizeof(Palavra));
    p->frequencia = 1;
    p->palavra = strdup(palavra);
    return p;
}
void LiberarPalavra(void* p)
{
    Palavra* t = (Palavra*)p;
    free(t->palavra);
    free(t);
}

char* GetPalavra(void* p)
{
    Palavra* t = (Palavra*)p;
    return t->palavra;
}

int GetFrequencia(void* p)
{
    Palavra* t = (Palavra*)p;
    return t->frequencia;
}

int SomaCaracteres(void* p)
{
    Palavra* t = (Palavra*)p;

    int total = 0;
    int tam = strlen(t->palavra);
    for(int i=0;i<tam;i++)
        total += t->palavra[i];

    return total;
}

int Comparar(void* a1, void* a2)
{
    Palavra* p1 = (Palavra*)a1;
    Palavra* p2 = (Palavra*)a2;

    return strcmp(p1->palavra,p2->palavra) == 0;
}
int CompararSort(const void* a1, const void* a2)
{
    Palavra* p1 = *(Palavra**)a1;
    Palavra* p2 = *(Palavra**)a2;

    int i = strcmp(p1->palavra,p2->palavra);

    if(i>0)
        return 1;
    else if(i<0)
        return -1;

    return 0;

}

void IncrementaPalavra(void* a)
{
     Palavra* t = (Palavra*)a;
     t->frequencia++;
}
void ImprimirPalavra(void* a)
{
     Palavra* t = (Palavra*)a;

     printf("%s %d\n",t->palavra,t->frequencia);
}

void* BuscaMaiorPalavra(void** vetor, int tam, int* fr)
{
    Palavra** p = (Palavra**)vetor;
    Palavra* buscado = NULL;
    int f= 0;

    for(int i=0;i<tam;i++)
    {
        *fr += p[i]->frequencia;
        if(p[i]->frequencia > f)
        {
            buscado = p[i];
            f = p[i]->frequencia;
        }
    }

    return (void*)buscado;
}