//Eduardo Vitor Ogawa
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "urna.h"

typedef struct cel Cel;

struct cel
{
    Eleitor* eleitor;
    Cel* anterior;
    Cel* proximo;
    int voto;
};

struct lista
{
    Cel* primeira;
    Cel* ultima;
    int totalVotos;
    int c1;
    int c2;
    int branco;
    int nulo;
};
    Lista* CriaLista()
    {
        Lista* l = malloc(sizeof(Lista));
        l->primeira = NULL;
        l->ultima = NULL;

        l->totalVotos = 0;
        l->branco = 0;
        l->c1 = 0;
        l->c2 = 0;
        l->nulo = 0;

        return l;
    }

    void LiberaCel(Cel* c)
    {
        LiberaEleitor(c->eleitor);
        free(c);
    }

    void LiberaLista(Lista* l)
    {
        Cel* atual = l->primeira;

        while(atual != NULL)
        {
            Cel* prox = atual->proximo;
            LiberaCel(atual);
            atual = prox;
        }

        free(l);
    }

    Cel* criaCel(Eleitor* e)
    {
        Cel* nova = malloc(sizeof(Cel));
        nova->anterior = NULL;
        nova->proximo = NULL;
        nova->eleitor = e;

        if(strcmp(GetVotoEleitor(e),"Candidato1")==0)
            nova->voto = 1;
        else if(strcmp(GetVotoEleitor(e),"Candidato2")==0)
            nova->voto = 2;
        else
            nova->voto = 3;

        return nova;
    }

    void InsereLista(Lista* l, Eleitor* e)
    {
        Cel* nova = criaCel(e);
        

        l->totalVotos++;

        if(strcmp(GetVotoEleitor(e),"Candidato1")==0)
            l->c1++;
        else if(strcmp(GetVotoEleitor(e),"Candidato2")==0)
            l->c2++;
        else if(strcmp(GetVotoEleitor(e),"B")==0)
            l->branco++;
        else if(strcmp(GetVotoEleitor(e),"N")==0)
            l->nulo++;


        if(l->primeira == NULL)
        {
            l->primeira = nova;
            l->ultima = nova;
            return;
        }

        l->ultima->proximo = nova;
        nova->anterior = l->ultima;
        l->ultima = nova;

    }

    float CalculaPorcentagem(int total, int cand)
    {
        return (cand*100.0)/total;
    }


    //Total de Votos: 12 | Candidato1: 4 | Candidato2: 3 | Brancos: 3 | Nulos: 2
//Percentuais validos: Candidato1 57.14% | Candidato2 42.86%
    void ImprimeLista(Lista* l,FILE*f)
    {
        Cel* atual = l->primeira;

        while(atual != NULL)
        {
            ImprimeEleitor(atual->eleitor,f);
            atual = atual->proximo;
        }

        int b = l->c1 + l->c2;
        fprintf(f,"Total de Votos: %d | Cndidato1: %d | Candidato2: %d | Brancos: %d | Nulos: %d\n",l->totalVotos,l->c1,l->c2,l->branco,l->nulo);
        fprintf(f,"Porcentuais validos: Candidato1 %.2f%% | Candidato2 %.2f%%\n",CalculaPorcentagem(b,l->c1),CalculaPorcentagem(b,l->c2));
    }

   
/*
    void Reorganiza(Lista* l)
    {
       for(Cel* i =l->primeira; i != NULL; i = i->proximo)
       {
            for(Cel*j = i->proximo; j!=NULL; j = j->proximo)
            {
                if(i->voto>j->voto)
                {
                    Eleitor* temp = i->eleitor;
                    int t = i->voto;

                    i->eleitor = j->eleitor;
                    i->voto = j->voto;

                    j->eleitor = temp;
                    j->voto = t;
                }
            }
       }
    }
*/
    
    // RESOLVENDO PROBLEMA DA ORDEM

        void Reorganiza(Lista* l)
    {
       for(Cel* i =l->primeira; i != NULL; i = i->proximo)
       {

            Cel* j = i->proximo;
            while(j != NULL)
            {

                Cel* prox = j->proximo;

                if(i->voto > j->voto)
                {
                    Cel* pos = criaCel(j->eleitor);
                    if(i==l->primeira)
                    {
                        l->primeira = pos;
                        i->anterior = pos;
                        pos->proximo = i;
                    }
                    else
                    {
                        i->anterior->proximo = pos;
                        pos->anterior = i->anterior;
                        i->anterior = pos;
                        pos->proximo = i;

                    }

                    if(j==l->ultima)
                    {
                        j->anterior->proximo = NULL;
                        l->ultima = j->anterior;
                    }
                    else
                    {
                        j->anterior->proximo = j->proximo;
                        j->proximo->anterior = j->anterior;
                    }

                    free(j);
                }

                j = prox;
            }
       }
    }
    


    void RetiraInvalidos(Lista* l)
    {
        Cel* atual = l->primeira;

        while(atual != NULL)
        {
            Cel* prox = atual->proximo;
            char* voto = GetVotoEleitor(atual->eleitor);

            if(strcmp(voto,"B")==0 || strcmp(voto,"N")==0)
            {
                if(atual == l->primeira && atual == l->ultima)
                    l->ultima = l->primeira = NULL;
                else if(atual == l->primeira)
                {
                    l->primeira = atual->proximo;
                    atual->proximo->anterior = NULL;
                }
                else if(atual == l->ultima)
                {
                    l->ultima = atual->anterior;
                    atual->anterior->proximo = NULL;
                }
                else
                {
                    atual->proximo->anterior = atual->anterior;
                    atual->anterior->proximo = atual->proximo;
                }
                
                
                l->totalVotos--;

               if(strcmp(voto,"B")==0)
                    l->branco--;
                else
                    l->nulo--;

                LiberaCel(atual);
            }
            
                atual = prox; 
        }
    }

