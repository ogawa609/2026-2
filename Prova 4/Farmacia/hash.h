#ifndef HASH_H
#define HASH_H

typedef struct hash Hash;
typedef struct cel Cel;
typedef void(*tIncrementa)(void* dado,int qnt);
typedef void (*tDecrementa)(void* dado, int qnt);
typedef void (*tLibera)(void*dado);
typedef void(*tImprime)(void* dado);
typedef int (*tCompara)(void* dado, void* dado2);
typedef int (*tSoma)(void* dado);
typedef void (*tEncadear)(void* dO,void* dd);
typedef void (*tAtualizar)(void* dado, void* nova);

Hash* CriaHash(tAtualizar atu, tIncrementa inc, tDecrementa dec, tLibera lib,tImprime imp,tCompara comp, tSoma soma, tEncadear enc);
void LiberaHash(Hash* h);
int InsereHash(Hash* h,void* dado);
void Redimensiona(Hash* h);
void* BUscaHash(Hash* h, void* chave);
void** TransfereVetor(Hash* h);
int funcHash(Hash* h, int num);


#endif