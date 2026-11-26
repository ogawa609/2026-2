#ifndef HASH_H
#define HASH_H

#include "palavra.h"


typedef struct hash Hash;

Hash Cria_Hash();
void Insere( Hash* tab,Palavra* a);
int Hash_func(Palavra* palavra);
void Redimensiona(Hash* tab,)
void LiberaHash(Hash* tab);




#endif
