#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Hash.h"
#include "Palavra.h"


int main()
{
    Hash* tab = CriaHash();

    char palavra[151];

    while(1)
    {
        scanf("%s",palavra);

        if(strcmp(palavra,"-1")==0)
            break;

        Palavra* nova = CriaPalavra(palavra);
        int f = InsereHash(tab,nova,SomaCaracteres,IncrementaPalavra,ComparaPalavra);
        if(!f)
            LiberaPalavra(nova);
    }

    int diferentes = 0;
    int total = 0;
    Palavra* maior = NULL;

   total = Total(tab,(void**)&maior);
   diferentes = TotalElementosDistintos(tab);

   void** vet = TranfereHashVetor(tab);
   qsort(vet,GetTamHash(tab),sizeof(void*),Comparacoes);

   for(int i=0;i<GetTamHash(tab);i++)
   {
        Imprimir(vet[i]);
   }

   printf("-----------------------------------\n");
   printf("%d palavras distintas encontradas\n",diferentes);
   printf("%d palavras no total\n",total);
   printf("%s de é a palavra de maior frequência (%d)\n",GetWord(maior),GetFrequencia(maior));

   free(vet);
   LiberaHash(tab,LiberaPalavra);

   return 0;
}