//Eduardo Vitor Ogawa
#ifndef ELEITOR_H
#define ELEITOR_H
typedef struct eleitor Eleitor;
Eleitor* CriaEleitor(char* nome, char genero,int idade);
void LiberaEleitor(Eleitor* e);
char* GetVotoEleitor(Eleitor* e);
char GetGeneroEleitor(Eleitor* e);
int GetIdadeEleitor(Eleitor* e);
void ImprimeEleitor(Eleitor* e,FILE*f);
#endif