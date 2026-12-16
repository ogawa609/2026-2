//EDUARDO VITOR OGAWA

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "jogo.h"

struct jogador 
{
    char* nome;
    int passe;
    int conducao;
    int drible;
    int recuperacao;
    int chute;

    int posseBola;
};

Jogador* CriaJgador(char* nome)
{
    Jogador* j = malloc(sizeof(Jogador));

    j->nome = strdup(nome);

    j->chute = 0;
    j->conducao = 0;
    j->drible = 0;
    j->passe = 0;
    j->recuperacao = 0;

    j->posseBola = 0;

    return j;
}

void InsereJogador(Jogador* j, char* acao, int num)
{
    if(strcmp("chute",acao)==0)
        j->chute++;

    else if(strcmp("passe",acao)==0)
        j->passe++;

    else if(strcmp("drible",acao)==0)
        j->drible++;

    else if(strcmp("conducao",acao)==0)
        j->conducao++;

    else if(strcmp("recuperacao",acao)==0)
        j->recuperacao++;

    j->posseBola += num;
}

void LiberaJogador(Jogador* j)
{
    free(j->nome);
    free(j);
}

char* GetNomeJogador(Jogador* j)
{
    return j->nome;
}
int GetTotalAcoesJogador(Jogador* j)
{
    return j->chute + j->conducao + j->drible + j->passe + j->recuperacao;
}
int GetTempoJgador(Jogador* j)
{
    return j->posseBola;
}

//Jogador: Bruno
//Tempo total de bola: 0
//Total acoes: 2 [passe:0,chute:0,drible:2,conducao:0,recuperacao:0]

void ImprimeJogador(Jogador* j,FILE* arq)
{
    fprintf(arq,"Jogador: %s\n",j->nome);
    fprintf(arq,"  Tempo total de bola: %d\n",j->posseBola);

    fprintf(arq,"  Total acoes: %d [passe:%d,chute:%d,drible:%d,conducao:%d,recuperacao:%d]\n",GetTotalAcoesJogador(j), 
    j->passe,j->chute,j->drible,j->conducao,j->recuperacao);
}