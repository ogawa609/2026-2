#ifndef ALUNO_H
#define ALUNO_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>


typedef struct aluno Aluno;
Aluno* CriaAluno(char* nome);
void LiberaAluno(Aluno* a);
void IncrementaPresenca(Aluno* a, char c);
char* GetNomeAluno(Aluno* a);
int GetPresencasAluno(Aluno* a);
int GetFaltaAluno(Aluno* a);
int ComparaALunos(Aluno* a1, char* a2);
void ImprimeAluno(Aluno* a);


#endif