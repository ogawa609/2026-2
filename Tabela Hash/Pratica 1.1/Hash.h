#ifndef HASH_H
#define HASH_H
typedef struct Celula Cel;
typedef struct hash Hash;
Hash* CriaHash();

void LiberaHash(Hash* tab, void(*func)(void* dado));
int InsereHash(Hash* tab, void* dado, int(*soma)(void* dado), void(*incrementa)(void*dado),int(*compara)(void* d1, void* d2));
void* BuscaHash(Hash* tab, void* chave, int(*soma)(void* dado),int(*compara)(void* d1, void* d2));

int FuncHash(Hash* tab, int chave);
void RedimensonaHash(Hash* tab, int(*soma)(void* dado), void(*incrementa)(void*dado),int(*compara)(void* d1, void* d2));
void** TranfereHashVetor(Hash* tab);

int TotalElementosDistintos(Hash* tab);
int Total(Hash* tab, void** buscado);
int GetTamHash(Hash* h);





#endif