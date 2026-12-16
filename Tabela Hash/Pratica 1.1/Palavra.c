#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Palavra.h"

struct palavra 
{
    char* word;
    int frequencia;
};

Palavra* CriaPalavra(char* word)
{
    Palavra* p = malloc(sizeof(Palavra));
    p->frequencia = 1;
    p->word = strdup(word);
    return p;
}

void LiberaPalavra(void* a)
{
    Palavra* p = (Palavra*)a;
    free(p->word);
    free(p);
}

char* GetWord(Palavra*p)
{
    return p->word;
}
int GetFrequencia(void* a)
{
    Palavra* p = (Palavra*)a;
    return p->frequencia;
}

int SomaCaracteres(void* d)
{
    Palavra* p = (Palavra*) d;
    int tam = strlen(p->word);
    int total = 0;
    for(int i =0; i<tam;i++)
    {
        total += p->word[i];
    }
    return total;
}
int ComparaPalavra(void* a1, void* a2)
{
    Palavra* p1 = (Palavra*)a1;
    Palavra* p2 = (Palavra*)a2;
    return strcmp(p1->word,p2->word) == 0;
}

void IncrementaPalavra(void* d)
{
    Palavra* p = (Palavra*)d;
    p->frequencia++;
}

int Comparacoes(const void* a1, const void* a2)
{
    Palavra* p1 = *(Palavra**)a1;
    Palavra* p2 = *(Palavra**)a2;

    if(strcmp(p1->word,p2->word)>0)
        return 1;
    else if (strcmp(p1->word,p2->word)<0)
        return -1;

        return 0;
}

void Imprimir(void* d)
{
    Palavra* p = (Palavra*)d;

    printf("%s %d\n",p->word,p->frequencia);
}