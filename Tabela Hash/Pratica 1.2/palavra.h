#ifndef PALAVRA_H
#define PALAVRA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct palavra Palavra;
Palavra* CriaPalavra(char* palavra);
void LiberarPalavra(void* p);
char* GetPalavra(void* p);
int GetFrequencia(void* p);
int SomaCaracteres(void* p);
int Comparar(void* a1, void* a2);
int CompararSort(const void* a1, const void* a2);
void IncrementaPalavra(void* a);
void ImprimirPalavra(void* a);
void* BuscaMaiorPalavra(void** vetor, int tam, int* fr);


#endif