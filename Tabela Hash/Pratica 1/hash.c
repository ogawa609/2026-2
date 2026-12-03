#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

struct hash
{
    int tamanho;
    int numeroElementos;

    Palavra** palavras;
};

tHash* CriaHash()
{
    tHash* tab = malloc(sizeof(tHash));
    tab->numeroElementos = 0;
    tab->tamanho = 7;
    tab->palavras = calloc(tab->tamanho,sizeof(Palavra*));

    return tab;
}


void LiberaHash(tHash* tab)
{
    for(int i=0;i<tab->numeroElementos;i++)
    {
        if(tab->palavras[i] != NULL)
        {
            LiberaPalavra(tab->palavras[i]);
        }
    }

    free(tab->palavras);
    free(tab);
}
int HashFunc(tHash* tab, int chave)
{
    return chave % tab->tamanho;
}
void InsereHash(tHash* tab, Palavra* p)
{
    Palavra* t = BuscaPalavraH(tab,p);
    if(t == NULL)
    {

        if(tab->numeroElementos > 0.75* tab->tamanho)
            redimensiona(tab);
            
        int i = HashFunc(tab,SomaCaract(p));

        if(tab->palavras[i] == NULL)
            tab->palavras[i] = p;
        else
            EncadeiaPalavra(tab->palavras[i],p);
    
    }
    else
    {
        IncrementaPalavra(t);
        LiberaPalavra(p);
    }
        
}

Palavra* BuscaPalavraH(tHash* tab, char* palavra)
{
    Palavra* buscada = NULL;
    for(int i=0;i<tab->numeroElementos;i++)
    {
        buscada = BuscaPalavra(tab->palavras[i],palavra);

        if(buscada != NULL)
            return buscada;
    }

    return buscada;
}

void redimensiona (tHash* tab)
{ 
    int max_ant = tab -> tamanho;
    Palavra** ant = tab ->palavras;
    tab ->numeroElementos = 0;
    tab -> tamanho *= 1.947; 
    tab ->palavras =  malloc(tab -> tamanho*sizeof (Palavra*));
    for (int i=0; i<tab ->tamanho; ++i)
        tab ->palavras[i] = NULL;

    for (int i=0; i< max_ant; ++i)
    {
        if (ant[i]) 
        {
            InsereHash(tab ,ant[i]);
        }
    }
    free(ant);
}