#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"
#include "aluno.h"

int main()
{
    FILE* arq = fopen("entrada.txt","r");
    Hash* h = CriaHash();
    int aulas = 0;
    fscanf(arq,"%d",&aulas);

    char nome[151];
    while(fscanf(arq,"%s",nome) ==1 )
    {
        Aluno* novo = BuscaHash(h,nome);
        if(novo == NULL)
        {
            novo = CriaAluno(nome);
            Cel* celula = CriaCel(novo);
            Inserir(h,celula);
        }
    }

    fclose(arq);

    char e[9];
    strcpy(e,"entrada0");
    e[8] = '\0';

    for(int i=0;i<aulas;i++)
    {
        e[7] = '0' + i;
        FILE* chamada = fopen(e,"r");
        char al[151];
        char pre;

        while(fscanf(chamada,"%s %c",al,&pre) == 2)
        {
            Aluno* buscado = BuscaHash(h,al);
            if(buscado != NULL)
                IncrementaPresenca(buscado,pre);
        }

        fclose(chamada);
    }

    Cel** vetor = TranfereVetor(h);

    for(int i=0;i<getelement(h);i++)
    {
        Imprimecel(vetor[i]);
    }


    free(vetor);
    LiberaHash(h);
    return 0;
}