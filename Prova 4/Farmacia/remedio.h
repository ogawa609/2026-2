#ifndef REMEDIO_H
#define REMEDIO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct remedio Remedio;
Remedio* CriaRemedio(char* codigo, char* nome, int qnt, float preco);
void LiberaRemedio(void* r);
void IncrementaEstoque(void* r, int qnt);
void DecrementaEstoque(void* r, int qnt);
int ComparaRemedio(void* r, void* cod);
char* getcodigo(void* r);
void ImprimeRemedio(void* r);
int somaCodigo(void* dado);
void EncadearRemedio(void* d1, void* d2);
void AtualizarRemedio(void* antigo, void* novas);


#endif