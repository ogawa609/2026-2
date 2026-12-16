#include "hash.h"
#include "palavra.h"

int main()
{
    Hash* h = CriaHash(IncrementaPalavra,Comparar,SomaCaracteres,ImprimirPalavra,LiberarPalavra);
    FILE* arq = fopen("entrada.txt","r");

    char palavra[151];
    while(fscanf(arq,"%s",palavra) == 1)
    {
        Palavra* nova = CriaPalavra(palavra);

        int i = InserirHash(h,nova);

        if(!i)
            LiberarPalavra(nova);
    }

    void** vetor = TransfereVetor(h);
    int tam = GetElementosDistintosHash(h);
    qsort(vetor,tam,sizeof(void*),CompararSort);

    ImprimirVetor(h,vetor);

    printf("------------------------------------\n");
    printf("%d palavras distintas encontradas\n",tam);
    int fr = 0;
    void* maior =  BuscaMaiorPalavra(vetor,tam,&fr);

    printf("%d palavras no total\n",fr);
    printf("%s é a palavra de maior frequência (%d)\n",GetPalavra(maior),GetFrequencia(maior));

    free(vetor);
    LiberaHash(h);
    fclose(arq);

    return 0;
}