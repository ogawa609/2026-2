#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Hash.h"
#include "Palavra.h"

 

 struct hash 
{
    void** vetor;
    int dimensao;
    int quantidadeElementos;
};

Hash* CriaHash()
{
    Hash* tab = malloc(sizeof(Hash));
    tab->dimensao = 7;
    tab->quantidadeElementos = 0;
    tab->vetor = calloc(tab->dimensao,sizeof(void*));

    return tab;
}



void LiberaHash(Hash* tab, void(*libera)(void* dado))
{
    for(int i=0;i<tab->dimensao;i++)
    {
        if(tab->vetor[i] != NULL)
           libera(tab->vetor[i]);
    }

    free(tab->vetor);
    free(tab);
}

int InsereHash(Hash* tab, void* dado, int(*soma)(void* dado), void(*incrementa)(void*dado),int(*compara)(void* d1, void* d2))
{

   void* buscado = BuscaHash(tab,dado,soma,compara);
   if(buscado != NULL)
    {
        incrementa(buscado);
        return 0;
    }

    if(tab->quantidadeElementos +1  > 0.75*tab->dimensao)
        RedimensonaHash(tab,soma,incrementa,compara);

    int chave = soma(dado);
    int indice = FuncHash(tab,chave);
    
   while(tab->vetor[indice] != NULL)
   {
        indice = (indice + 1) % tab->dimensao;
   }

   tab->vetor[indice] = dado;
   tab->quantidadeElementos++;
   return 1;
}

void* BuscaHash(Hash* tab, void* chave, int(*soma)(void* dado),int(*compara)(void* d1, void* d2))
{
    int c = soma(chave);
    int h = FuncHash(tab,c);

    while(tab->vetor[h] != NULL)
    {
            if(compara(chave,tab->vetor[h]))
                return tab->vetor[h];

            h = (h+1) % tab->dimensao;
    }

    return NULL;

}

int FuncHash(Hash* tab, int chave)
{
    return chave % tab->dimensao;
}
void RedimensonaHash(Hash* tab, int(*soma)(void* dado), void(*incrementa)(void*dado),int(*compara)(void* d1, void* d2))
{
    void** vetor = calloc(tab->quantidadeElementos,sizeof(void*));

    int j=0;
    for(int i=0;i<tab->dimensao;i++)
    {
        if(tab->vetor[i] != NULL)
        {
            vetor[j]  = tab->vetor[i];
            tab->vetor[i] = NULL;
            j++;
        }
    }

    tab->dimensao *= 1.947;
    tab->quantidadeElementos = 0;

    tab->vetor = realloc(tab->vetor,tab->dimensao*sizeof(void*));

    for(int i=0;i<tab->dimensao;i++)
        tab->vetor[i] = NULL;

    for(int i =0;i<j;i++)
    {
        InsereHash(tab,vetor[i],soma,incrementa,compara);
    }

    free(vetor);

}
void** TranfereHashVetor(Hash* tab)
{
    void** vet = calloc(tab->quantidadeElementos,sizeof(void*));

    int j = 0;
    for(int i=0;i<tab->dimensao;i++)
    {
        if(tab->vetor[i] != NULL)
        {
            vet[j] = tab->vetor[i];
            j++;
        }
    }

    return vet;
}

int TotalElementosDistintos(Hash* tab)
{
    return tab->quantidadeElementos;
}

int Total(Hash* tab, void** buscado)
{
    int total = 0;
    int maior = 0;

    for(int i=0;i<tab->dimensao;i++)
    {
        if(tab->vetor[i] != NULL)
        {
            int f = GetFrequencia(tab->vetor[i]);
            total += f;

            if(f>maior)
            {
                maior = f;
                *buscado = tab->vetor[i];
            }
        }
            
    }

    return total;
}

int GetTamHash(Hash* h)
{
    return h->quantidadeElementos;
}