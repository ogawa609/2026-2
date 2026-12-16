//Eduardo Vitor Ogawa

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "abb.h"

int main()
{
    Abb* arv = Cria();

    FILE* arq = fopen("entrada2.txt","r");
    FILE* saida = fopen("saida.txt","w");

    char jogador[151];
    char acao[51];
    int numero = 0;

    while(fscanf(arq,"%s %s %d",jogador,acao,&numero) != EOF)
    {
   
        if(Existe(arv,jogador))
        {
            Jogador* buscado = Busca(arv,jogador);
            InsereJogador(buscado,acao,numero);
        }
        else
        {
            Jogador* novo = CriaJgador(jogador);
            InsereJogador(novo,acao,numero);
            arv = Insere(arv,novo);
        }
            
    }

    fprintf(saida,"===============================\n");
    fprintf(saida,"Imprime a árvore, com a notação <raiz esq dir> e <> caso vazia:\n");
    ImprimePadrao(arv,saida);
    fprintf(saida,"\n===============================\n");

    fprintf(saida,"Imprime desempenho dos Jogadores (ordem alfabética):\n");
    

    Imprime(arv,saida);

    fprintf(saida,"\n===============================\n");
    fprintf(saida,"Imprime Dados Gerais\n");
    fprintf(saida,"===============================\n");
    fprintf(saida,"Tempo de bola do Brasil: %d\n",TempoTotal(arv));

    Jogador* big = JogadorMaisTempo(arv);
    fprintf(saida,"Jogador com maior tempo de bola: Douglas; Tempo: %d\n",GetTempoJgador(big));
    Jogador* action = JogadorMaisAcoes(arv);
    fprintf(saida,"Jogador com maior número de ações: Gabriel; Ações: %d",GetTotalAcoesJogador(action));

    fclose(saida);
    fclose(arq);
    LiberarArv(arv);

    return 0;
}

