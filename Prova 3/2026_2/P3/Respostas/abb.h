//EDUARDO VITOR OGAWA
#ifndef ABB_H
#define ABB_H

#include "jogo.h"

typedef struct abb Abb;
Abb* Cria();
Abb* CriaArv(Jogador* j,Abb* direita, Abb* esquerda);
int Existe(Abb* arv, char* nome);
Jogador* Busca(Abb* arv, char* nome);
Abb* Insere(Abb* arv, Jogador* jogaor);
void Imprime(Abb* arv,FILE* arq);
void LiberarArv(Abb* arv);
void ImprimePadrao(Abb* arv, FILE* arq);

int TempoTotal(Abb* arv);
Jogador* JogadorMaisTempo(Abb* arv);
Jogador* JogadorMaisAcoes(Abb* arv);

#endif