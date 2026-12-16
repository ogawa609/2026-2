#include "palavra.h"
#include "hash.h"

struct hash 
{
    void** vetor;
    int dimensao;
    int elementos;

    
    tsoma soma;
    tcompara compara;
    tincrementa incrementa;
    timprimir imprimir;
    tlibera libera;
};

Hash* CriaHash(tincrementa inc, tcompara compara, tsoma soma, timprimir imp,tlibera libera)
{
    Hash* h = malloc(sizeof(Hash));
    h->dimensao = 7;
    h->elementos = 0;
    h->vetor = calloc(h->dimensao,sizeof(void*));
    h->compara = compara;
    h->imprimir = imp;
    h->incrementa = inc;
    h->libera = libera;
    h->soma = soma;

    return h;
}

void LiberaHash(Hash* h)
{
    for(int i=0;i<h->dimensao;i++)
    {
        if(h->vetor[i] != NULL)
        {
            h->libera(h->vetor[i]);
        }
    }

    free(h->vetor);
    free(h);
}

void RedimensionaHash(Hash* h)
{
    void** vetor = calloc(h->elementos,sizeof(void*));
    int j = 0;
    for(int i=0;i<h->dimensao;i++)
    {
        if(h->vetor[i] != NULL)
        {
            vetor[j] = h->vetor[i];
            j++;
        }
    }

    h->dimensao *= 1.947;
    int elem = h->elementos;
    h->elementos = 0;
    h->vetor = realloc(h->vetor,h->dimensao*sizeof(void*));

    for(int i=0;i<h->dimensao;i++)
        h->vetor[i] = NULL;

    for(int i=0;i<elem;i++)
        InserirHash(h,vetor[i]);

    free(vetor);
}

int InserirHash(Hash* h, void* dado)
{
    if(h->elementos +1 > 0.75*h->dimensao)
        RedimensionaHash(h);

    void* buscado = BuscaHash(h,dado);

    if(buscado == NULL)
    {
        int num = h->soma(dado);
        int indice = funcHah(h,num);

        while(h->vetor[indice] != NULL)
            indice = (indice + 1) % h->dimensao;

        h->vetor[indice] = dado;
        h->elementos++;
        return 1;
    }
    
    
        h->incrementa(buscado);
        return 0;
    
}
int funcHah(Hash* h, int chave)
{
    return chave % h->dimensao;
}
void* BuscaHash(Hash* h, void* chave)
{
    int num = h->soma(chave);
    int indice = funcHah(h,num);

    while(h->vetor[indice] != NULL)
    {
        if(h->compara(h->vetor[indice],chave))
            return h->vetor[indice];

        indice = (indice + 1)%h->dimensao;
    }


    return NULL;
}

void** TransfereVetor(Hash* h)
{
    void** vetor = calloc(h->elementos,sizeof(void*));
    int j = 0;
    for(int i=0;i<h->dimensao;i++)
    {
        if(h->vetor[i] != NULL)
        {
            vetor[j] = h->vetor[i];
            j++;
        }
    }

    return vetor;
}

int GetElementosDistintosHash(Hash* h)
{
    return h->elementos;
}
void ImprimirVetor(Hash* h, void** vetor)
{
    for(int i=0;i<h->elementos;i++)
    {
        h->imprimir(vetor[i]);
    }
}