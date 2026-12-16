//EDUARDO VITOR OGAWA

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "abb.h"

struct abb 
{
    Jogador* jogador;
    Abb* esquerda;
    Abb* direita;
};

Abb* Cria()
{
    return NULL;
}

Abb* CriaArv(Jogador* j,Abb* direita, Abb* esquerda)
{
    Abb* arv = malloc(sizeof(Abb));
    arv->jogador = j;
    arv->direita = direita;
    arv->esquerda = esquerda;

    return arv;
}

int Existe(Abb* arv, char* nome)
{
    if(arv== NULL)
        return 0;

    if(strcmp(GetNomeJogador(arv->jogador),nome)>0)
        return Existe(arv->esquerda,nome);
    
    else if(strcmp(GetNomeJogador(arv->jogador),nome)<0)
        return Existe(arv->direita,nome);

    return 1;
}

Jogador* Busca(Abb* arv, char* nome)
{
    if(arv== NULL)
        return NULL;

    if(strcmp(GetNomeJogador(arv->jogador),nome)>0)
        return Busca(arv->esquerda,nome);
    
    else if(strcmp(GetNomeJogador(arv->jogador),nome)<0)
        return Busca(arv->direita,nome);

    return arv->jogador;
}

Abb* Insere(Abb* arv, Jogador* jogaor)
{
    if(arv == NULL)
        arv = CriaArv(jogaor,Cria(),Cria());

    else if(strcmp(GetNomeJogador(arv->jogador),GetNomeJogador(jogaor)) > 0)
        arv->esquerda = Insere(arv->esquerda,jogaor);
    
    else
        arv->direita = Insere(arv->direita,jogaor);

    return arv;
}

void Imprime(Abb* arv, FILE* a)
{
    if(arv == NULL)
        return;
    
    Imprime(arv->esquerda,a);
    ImprimeJogador(arv->jogador,a);
    Imprime(arv->direita,a);

    
}

void LiberarArv(Abb* arv)
{
    if(arv == NULL)
        return;
        
    LiberarArv(arv->direita);
    LiberarArv(arv->esquerda);

    LiberaJogador(arv->jogador);
    free(arv);

}
void ImprimePadrao(Abb* arv, FILE* a)
{
    if(arv == NULL)
    {
        fprintf(a,"<>");
        return;
    }
        

    fprintf(a,"<");
        fprintf(a,"%s",GetNomeJogador(arv->jogador));

        ImprimePadrao(arv->esquerda,a);
        ImprimePadrao(arv->direita,a);
    
    fprintf(a,">");
}

int TempoTotal(Abb* arv)
{
    if(arv == NULL)
        return 0;

    return GetTempoJgador(arv->jogador) + TempoTotal(arv->direita) + TempoTotal(arv->esquerda);
}
Jogador* JogadorMaisTempo(Abb* arv)
{
    if(arv == NULL)
        return NULL;

    if(arv->direita == NULL && arv->esquerda == NULL)
        return arv->jogador;

    Jogador* je = JogadorMaisTempo(arv->esquerda);
    Jogador* jd = JogadorMaisTempo(arv->direita);

    int te = 0;
    int td = 0;

    if(je != NULL)
        te = GetTempoJgador(je);
    if(jd != NULL)
        td = GetTempoJgador(jd);

        int ta = GetTempoJgador(arv->jogador);

    if(te>td)
    {
        if(te > ta)
            return je;
        else
            return arv->jogador;
    }
    else
    {
        if(td > ta)
            return jd;
        else
            return arv->jogador;
    }
}

Jogador* JogadorMaisAcoes(Abb* arv)
{
    if(arv == NULL)
        return NULL;

    if(arv->direita == NULL && arv->esquerda == NULL)
        return arv->jogador;

    Jogador* je = JogadorMaisAcoes(arv->esquerda);
    Jogador* jd = JogadorMaisAcoes(arv->direita);

    int te = 0;
    int td = 0;

    if(je != NULL)
        te = GetTotalAcoesJogador(je);
    if(jd != NULL)
        td = GetTotalAcoesJogador(jd);

        int ta = GetTotalAcoesJogador(arv->jogador);

    if(te>td)
    {
        if(te > ta)
            return je;
        else
            return arv->jogador;
    }
    else
    {
        if(td > ta)
            return jd;
        else
            return arv->jogador;
    }
}
