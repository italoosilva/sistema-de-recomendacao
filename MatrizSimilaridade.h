#ifndef SIMILARIDADE_H
#define SIMILARIDADE_H

#include <vector>
#include "ListaCompras.h"
#include "CSR.h"

typedef struct {
    int numClientes;
    int algoritmo;
    std::vector<std::vector<double>> Similaridade;
    matrizCSR S;
} MatrizSimilaridade;

int CalcularSimilaridade(MatrizSimilaridade *matriz, Lista *listaCompras, int algoritmo);

int ClienteSimilar(MatrizSimilaridade *matriz, int cliente);

double SimilaridadeClientes(MatrizSimilaridade *matriz, int cliente1, int cliente2);

#endif
