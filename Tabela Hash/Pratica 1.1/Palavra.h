#ifndef PALAVRA_H
#define PALAVRA_H

typedef struct palavra Palavra;
Palavra* CriaPalavra(char* word);
void LiberaPalavra(void* p);
char* GetWord(Palavra*p);
int GetFrequencia(void* p);
int SomaCaracteres(void* p);
int ComparaPalavra(void* p1, void* p2);
void IncrementaPalavra(void* d);
int Comparacoes(const void* a1, const void* a2);
void Imprimir(void* d);
#endif