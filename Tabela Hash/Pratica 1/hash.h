#ifndef HASH_H
#define HASH_H

#include "palavra.h"


typedef struct hash tHash;
tHash* CriaHash();
void LiberaHash(tHash* tab);
int HashFunc(tHash* tab, int chave);
void InsereHash(tHash* tab, char* p);
Palavra* BuscaPalavraH(tHash* tab, char* palavra);
void Imprime(tHash* tab);
void redimensiona (tHash* tab);
int ContaHash(tHash* tab);
Palavra** Trasferir(tHash* tab);





#endif
