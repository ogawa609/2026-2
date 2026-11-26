//Eduardo Vitor Ogawa
#ifndef URNA_H
#define URNA_H

#include "eleitor.h"

    typedef struct lista Lista;
    Lista* CriaLista();
    void LiberaLista(Lista* l);
    void InsereLista(Lista* l, Eleitor* e);
    void ImprimeLista(Lista* l,FILE* f);
    void Reorganiza(Lista* l);
    void RetiraInvalidos(Lista* l);
#endif