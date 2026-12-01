#ifndef CSR_H
#define CSR_H

#include <vector>
#include "ListaCompras.h"

typedef struct {
    std::vector<double> values;
    std::vector<int> col_index;
    std::vector<int> row_ptr;
} matrizCSR;

std::vector<std::vector<int>> criaComprasDensa(Lista *dados);
void criaComprasCSR(Lista *dados, const std::vector<std::vector<int>> &MatrizComprasDensa, matrizCSR *A);
void criaInterseccaoCSR(matrizCSR *A, matrizCSR *C);
void criaSimilaridadeCSR(matrizCSR *A, matrizCSR *C, matrizCSR *S);

#endif  