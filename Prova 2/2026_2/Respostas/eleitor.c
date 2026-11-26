//Eduardo Vitor Ogawa
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "eleitor.h"

struct eleitor 
{
    char* voto;
    char genero;
    int idade;
};

Eleitor* CriaEleitor(char* nome, char genero,int idade)
{
    Eleitor* e = malloc(sizeof(Eleitor));
    e->genero = genero;
    e->idade = idade;
    e->voto = strdup(nome);

    return e;
}
void LiberaEleitor(Eleitor* e)
{
    free(e->voto);
    free(e);
}
char* GetVotoEleitor(Eleitor* e)
{
    return e->voto;
}
char GetGeneroEleitor(Eleitor* e)
{
    return e->genero;
}
int GetIdadeEleitor(Eleitor* e)
{
    return e->idade;
}
void ImprimeEleitor(Eleitor* e,FILE*f)
{
    //Voto: Candidato1, Sexo: M, Idade: 40

    fprintf(f,"Voto: %s, sexo: %c, Idade: %d\n",e->voto,e->genero,e->idade);
}