#include "hash.h"

struct hash 
{
    Cel** alunos;
    int dimensao;
    int elementos;
    int posicao;
};
 struct cel
 {
    Aluno* aluno; //CRIAR STRUCT PARA CELULA É FURADA
    Cel* proximo;
 };


Hash* CriaHash()
{
    Hash* h = malloc(sizeof(Hash));
    h->dimensao = 7;
    h->elementos = 0;
    h->alunos = calloc(h->dimensao,sizeof(Cel*));
    h->posicao = 0;

    return h;
}
void LiberaCel(Cel* c)
{
    
    while(1)
    {
        if(c == NULL)
            break;
    
        Cel* prox = c->proximo;
        LiberaAluno(c->aluno);
        free(c);
        c = prox;
    }
}

void LiberaHash(Hash* h)
{
    for(int i=0;i<h->dimensao;i++)
    {
        if(h->alunos[i] != NULL)
            LiberaCel(h->alunos[i]);
    }

    free(h->alunos);
    free(h);
}

Cel* CriaCel(Aluno* a)
{
    Cel* c = malloc(sizeof(Cel));
    c->aluno = a;
    c->proximo = NULL;
    return c;
}

void EncadearCelula(Hash* h, int i, Cel* nova)
{
    nova->proximo = h->alunos[i];
    h->alunos[i] = nova;
}

void Inserir(Hash* h, Cel* b)
{

    if(h->elementos+1 > 0.75*h->dimensao)
        Redimensiona(h);
    
        
        Aluno* a = b->aluno;
        char* nome = GetNomeAluno(a);
        int tam = strlen(nome);
        int num = 0;
        for(int i=0;i<tam;i++)
            num += nome[i];

        int indice = funcHash(h,num);

        if(h->alunos[indice] == NULL)
        {
            h->alunos[indice] = b;
            h->posicao++;
        }
            
        else
            EncadearCelula(h,indice,b);

        h->elementos++;
    
}
int funcHash(Hash* h, int num)
{
    return num % h->dimensao;
}

Aluno* BuscaHash(Hash* h, char* chave)
{
    int tam = strlen(chave);
    int num = 0;
    for(int i=0;i<tam;i++)
        num += chave[i];

    int indice = funcHash(h,num);

    Cel* atual = h->alunos[indice];
    while(1)
    {
        if(atual == NULL)
            return NULL;

        Aluno* temp = atual->aluno;
        
        if(ComparaALunos(temp,chave))
            return temp;
        
        atual = atual->proximo;
    }

    return NULL;

}
Cel** TranfereVetor(Hash* h)
{
    Cel** vetor = malloc(h->posicao*sizeof(Cel*));
    int j= 0;
    for(int i=0;i<h->dimensao;i++)
    {
        if(h->alunos[i] != NULL)
        {
            vetor[j] = h->alunos[i];
            j++;
        }

    }

    return vetor;

}
void Redimensiona(Hash* h)
{
    Cel** vetor = TranfereVetor(h);
    int tam = h->posicao;
    h->dimensao *= 1.947;
    h->elementos = 0;
    h->posicao = 0;

    h->alunos = realloc(h->alunos,h->dimensao*sizeof(Cel*));

    for(int i=0;i<h->dimensao;i++)
        h->alunos[i] = NULL;

    for(int i=0;i<tam;i++)
        Inserir(h,vetor[i]);

        free(vetor);
}
int getelement(Hash* h)
{
    return h->elementos;
}
void Imprimecel(Cel* c)
{
    while(1)
    {
        if(c == NULL)
            break;
        ImprimeAluno(c->aluno);
        c = c->proximo;
    }
}