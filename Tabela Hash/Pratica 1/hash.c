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
    for(int i=0;i<tab->tamanho;i++)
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
void InsereHash(tHash* tab, char* p)
{
    Palavra* t = BuscaPalavraH(tab,p);
    if(t == NULL)
    {

        Palavra* nova = CriaPalavra(p);

        if(tab->numeroElementos > 0.75* tab->tamanho)
            redimensiona(tab);
            
        int i = HashFunc(tab,SomaCaract(p));

        if(tab->palavras[i] == NULL)
        {
            tab->palavras[i] = nova;
        }
            
        else
            EncadeiaPalavra(tab->palavras[i],nova);
        tab->numeroElementos++;
    }
    else
    {
        IncrementaPalavra(t);
        
    }
        
}

Palavra* BuscaPalavraH(tHash* tab, char* palavra)
{
    Palavra* buscada = NULL;
   

    int key = SomaCaract(palavra);
    int i = HashFunc(tab,key);

        buscada = BuscaPalavra(tab->palavras[i],palavra);
    return buscada;
}

void redimensiona (tHash* tab)
{ 
    int max_ant = tab -> tamanho;
    Palavra** ant = tab ->palavras;
    tab ->numeroElementos = 0;
    tab -> tamanho *= 1.947; 
    tab ->palavras =  malloc(tab -> tamanho*sizeof (Palavra*));

    for (int i=0; i<tab ->tamanho; i++)
        tab ->palavras[i] = NULL;

    for (int i=0; i< max_ant; ++i)
    {
        if (ant[i]) 
        {
            InsereHash(tab ,GetPalavra(ant[i]));
        }
    }
    free(ant);
}

int ContaHash(tHash* tab)
{
    int total = 0;

    for(int i=0;i<tab->numeroElementos;i++)
        total += ContaLista(tab->palavras[i]);

    return total;
}

Palavra** Trasferir(tHash* tab)
{
    int tam = ContaHash(tab);
    Palavra** vet = calloc(tam,sizeof(Palavra*));
    int indice = 0;
    for(int i=0;i<tab->tamanho;i++)
    {
        if(indice==tam)
            break;

        if(tab->palavras[i]==NULL)
            continue;
        else
        {
            vet[indice] = tab->palavras[i];
            indice ++;

            Palavra* prox = GetLista(tab->palavras[i]);
            while(1)
            {
                if(prox == NULL)
                    break;
                
                vet[indice] = prox;
                indice++;

                prox = GetLista(prox);
            }
        }
    }
    
    return vet;
}

void Imprime(tHash* tab)
{
    Palavra** vet = Trasferir(tab);
    qsort(vet,tab->numeroElementos,sizeof(Palavra*),compara);

    for(int i=0;i<tab->numeroElementos;i++)
    {
        ImprimirPalavra(vet[i]);
    }

    free(vet);
}