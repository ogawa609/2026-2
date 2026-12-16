#include "aluno.h"

struct aluno 
{
    char* nome;
    int presencas;
    int faltas;

};

Aluno* CriaAluno(char* nome)
{
    Aluno* a = malloc(sizeof(Aluno));
    a->faltas =0;
    a->presencas =0;
    a->nome = strdup(nome);
    return a;
}
void LiberaAluno(Aluno* a)
{
    free(a->nome);
    free(a);

}
void IncrementaPresenca(Aluno* a, char c)
{
    if(c == 'P')
        a->presencas++;
    else
        a->faltas++;
}

char* GetNomeAluno(Aluno* a)
{
    return a->nome;
}
int GetPresencasAluno(Aluno* a)
{
    return a->presencas;
}
int GetFaltaAluno(Aluno* a)
{
    return a->faltas;
}
int ComparaALunos(Aluno* a1, char* nome)
{
    return strcmp(a1->nome,nome) ==0;
}
void ImprimeAluno(Aluno* a)
{
    printf("%s %dP %dF\n",a->nome,a->presencas,a->faltas);
}

