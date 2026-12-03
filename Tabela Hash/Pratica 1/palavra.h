#ifndef PALAVRA_H
#define PALAVRA_H

typedef struct palavra Palavra;

Palavra* CriaPalavra(char* palavra);
void LiberaPalavra(Palavra* p);
void IncrementaPalavra(Palavra* p);
int GetFrequenciaPalavra(Palavra* p);
char* GetPalavra(Palavra* p);
void ImprimirPalavra(Palavra* p);
void EncadeiaPalavra(Palavra* ini, Palavra* nova);
Palavra* BuscaPalavra(Palavra* p, char* chave);
int SomaCaract(Palavra* p);



#endif