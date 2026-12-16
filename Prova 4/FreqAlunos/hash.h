#ifndef HASH_H
#define HASH_H

#include "aluno.h"

typedef struct hash Hash;
typedef struct cel Cel;


Hash* CriaHash();
void LiberaHash(Hash* h);
void Inserir(Hash* h, Cel* a);
Cel* CriaCel(Aluno* a);
int funcHash(Hash* h, int num);
Aluno* BuscaHash(Hash* h, char* chave);
void Redimensiona(Hash* h);
Cel** TranfereVetor(Hash* h);
int getelement(Hash* h);
void Imprimecel(Cel* c);

#endif