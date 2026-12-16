#include "remedio.h"

struct remedio 
{
    char* codigo;
    char* nome;
    int estoque;
    float preco;

    Remedio* proximo;
};
Remedio* CriaRemedio(char* codigo, char* nome, int qnt, float preco)
{
    Remedio* r = malloc(sizeof(Remedio));
    r->codigo = strdup(codigo);
    r->estoque = qnt;
    r->preco = preco;
    r->nome = strdup(nome);
    r->proximo = NULL;

    return r;
}
void LiberaRemedio(void* r)
{
    Remedio* a = (Remedio*)r;
    free(a->nome);
    free(a);
}
void IncrementaEstoque(void* r, int qnt)
{
     Remedio* a = (Remedio*)r;

     a->estoque += qnt;

}
void DecrementaEstoque(void* r, int qnt)
{
    Remedio* a = (Remedio*)r;
    a->estoque -= qnt;
}
int ComparaRemedio(void* r, void* c)
{
    Remedio* a = (Remedio*)r;
    char* cod = (char*)c;
    return strcmp(a->codigo,cod) == 0;
}
char* getcodigo(void* r)
{
    Remedio* a = (Remedio*)r;
    return a->codigo;
}
void ImprimeRemedio(void* r)
{
    printf("Codigo: %s | Nome: %s | Quantidade: %d | Preco: %.2f\n");
}

int somaCodigo(void* dado)
{
     Remedio* a = (Remedio*)dado;
     int tam = strlen(a->codigo);
     int t = 0;
     for(int i=0;i<tam;i++)
        t += a->codigo[i];

    return t;
}
void EncadearRemedio(void* d1, void* d2)
{
     Remedio* atual = (Remedio*)d1;
    Remedio* novo = (Remedio*)d2;

    while(atual->proximo != NULL)
    {
        atual = atual->proximo;
    }

    atual->proximo = novo;
}
void AtualizarRemedio(void* antigo, void* novas)
{
     Remedio* a1 = (Remedio*)antigo;
      Remedio* a2 = (Remedio*)novas;

      a1->estoque += a2->estoque;
      a1->preco = a2->preco;
      strcpy(a1->nome,a2->nome);

      LiberaRemedio(a2);
}