//EDUARDO VITOR OGAWA

#ifndef JOGADOR_H
#define JOGADOR_H

typedef struct jogador Jogador;
Jogador* CriaJgador(char* nome);
void InsereJogador(Jogador* j, char* acao, int num);
void LiberaJogador(Jogador* j);
char* GetNomeJogador(Jogador* j);
int GetTotalAcoesJogador(Jogador* j);
int GetTempoJgador(Jogador* j);

void ImprimeJogador(Jogador* j,FILE* arq);
#endif