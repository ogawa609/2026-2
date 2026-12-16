#include "hash.h"
#include "remedio.h"


struct hash
{
    void** vetor;
    int dimensao;
    int elementos;

    tCompara comparar;
    tDecrementa decrementar;
    tImprime imprimir;
    tLibera liberar;
    tIncrementa incrementar;
    tSoma soma;
    tEncadear encadear;
    tAtualizar atualizar;
};



Hash* CriaHash(tAtualizar atu, tIncrementa inc, tDecrementa dec, tLibera lib,tImprime imp,tCompara comp, tSoma soma, tEncadear enc)
{
    Hash* h = malloc(sizeof(Hash));
    h->comparar = comp;
    h->decrementar = dec;
    h->imprimir = imp;
    h->incrementar = inc;
    h->liberar = lib;
    h->encadear = enc;
    h->soma = soma;
    h->atualizar = atu;
    h->dimensao = 7;
    h->elementos = 0;
    h->vetor = calloc(h->dimensao,sizeof(void*));

    return h;
}

void LiberaHash(Hash* h)
{
    for(int i=0;i<h->dimensao;i++)
    {
        if(h->vetor[i] != NULL)
        {
            h->liberar(h->vetor[i]);
        }
    }
    free(h->vetor);
    free(h);
}
int InsereHash(Hash* h,void* dado)
{
    if(h->elementos + 1 > 0.75*h->dimensao)
        Redimensiona(h);

    void* buscado = BUscaHash(h,dado);
     
    if(buscado == NULL)
    {
        int num = h->soma(dado);
        int indice = funcHash(h,num);

        if(h->vetor[indice] != NULL)
            h->encadear(h->vetor[indice],dado);
        else
        {
            h->vetor[indice] = dado;
        } 

        h->elementos++;
        
        return 1;
    }

    h->atualizar(buscado,dado);
    return 0;

}
void Redimensiona(Hash* h)
{
    void** vetor = calloc(h->elementos,sizeof(void*));
    int elem = h->elementos;
    int j =0;
    for(int i=0;i<h->dimensao;i++)
    {
        if(h->vetor[i] != NULL)
            vetor[j] = h->vetor[i];

    }

    h->dimensao *= 1.947;
    h->elementos = 0;

    h->vetor = realloc(h->vetor,h->dimensao*sizeof(void*));
    for(int i=0;i<h->dimensao;i++)
        h->vetor[i] = NULL;

    for(int i=0;i<elem;i++)
    {
        InsereHash(h,vetor[i]);
    }

    free(vetor);
}
void* BUscaHash(Hash* h, void* chave)
{
    int num = h->soma(chave);
    int indice = funcHash(h,num);

    void* buscado = h->vetor[indice];
    if(buscado == NULL)
        return NULL;

    return 
}
void** TransfereVetor(Hash* h);
int funcHash(Hash* h, int num)
{
    return num % h->dimensao;
}