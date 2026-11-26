//Eduardo Vitor Ogawa
#include <stdio.h>
#include <stdlib.h>
#include "eleitor.h"
#include "urna.h"

int main()
{
    FILE* f= fopen("entrada1.txt","r");
    Lista* urna = CriaLista();

    char voto[51];
    char genero;
    int idade;

    while(fscanf(f,"%s %c %d",voto,&genero,&idade) != EOF)
    {
        Eleitor* eleitor = CriaEleitor(voto,genero,idade);
        InsereLista(urna,eleitor);
    }

    fclose(f);

    printf("====== URNA ORIGINAL =====\n");
    ImprimeLista(urna);

    printf("\n");

    printf("====== URNA REORGANIZADA =====\n");
    Reorganiza(urna);
    ImprimeLista(urna);

    printf("\n");

    printf("====== URNA SEM BRANCOS E NULOS =====\n");
    RetiraInvalidos(urna);
    ImprimeLista(urna);

    LiberaLista(urna);
    return 0;
}