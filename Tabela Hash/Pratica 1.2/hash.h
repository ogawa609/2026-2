#ifndef HASH_H
#define HASH_H
typedef struct hash Hash;

typedef int(*tcompara)(void*, void*);
typedef void(*tincrementa)(void*);
typedef void(*tlibera)(void* );
typedef int (*tsoma)(void* );
typedef void (*timprimir)(void* );

Hash* CriaHash(tincrementa inc, tcompara compara, tsoma soma, timprimir imp,tlibera libera);
void LiberaHash(Hash* h);
void RedimensionaHash(Hash* h);
int InserirHash(Hash* h, void* dado);
int funcHah(Hash* h, int chave);
void* BuscaHash(Hash* h, void* chave);
void** TransfereVetor(Hash* h);
void ImprimirVetor(Hash* h, void** vetor);

int GetElementosDistintosHash(Hash* h);



#endif