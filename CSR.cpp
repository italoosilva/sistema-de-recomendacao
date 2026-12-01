#include "CSR.h"
#include <list>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> criaComprasDensa(Lista *dados) {
    int linhas = dados->clientes.size();
    int colunas = dados->produtos.size();

    vector<vector<int>> MatrizComprasDensa(linhas, vector<int>(colunas,0));

    for (int i = 0; i<linhas; i++) {
        for (int p : dados->comprasCliente[i]) {
            MatrizComprasDensa[i][p] = 1;
        }
    }
    return MatrizComprasDensa;
}

void criaComprasCSR(Lista *dados, const vector<vector<int>> &MatrizComprasDensa, matrizCSR *A) {
    int cont = 0;
    A->row_ptr.push_back(cont);

    int linhas = dados->clientes.size();
    int colunas = dados->produtos.size();

    for (int i=0; i < linhas; i++) {;
        for (int j=0; j<colunas;j++) {

            if (MatrizComprasDensa[i][j] != 0) {
                A->col_index.push_back(j);
                A->values.push_back(1);
                cont++;
            }
        }
        A->row_ptr.push_back(cont);
    }
    return;
}

void criaInterseccaoCSR(matrizCSR *A, matrizCSR *C) {
    int num_clientes = A->row_ptr.size() - 1;

    C->row_ptr.push_back(0);
    int cont = 0;

    for (int i=0; i < num_clientes; i++) {
        for (int j=0; j < num_clientes; j++) {

            int soma = 0;
            
            int inicioLinhaI = A->row_ptr[i];
            int fimLinhaI = A->row_ptr[i+1];
            int inicioLinhaJ = A->row_ptr[j];
            int fimLinhaJ = A->row_ptr[j+1];

            while (inicioLinhaI < fimLinhaI && inicioLinhaJ < fimLinhaJ) {
                if (A->col_index[inicioLinhaI] == A->col_index[inicioLinhaJ]) {
                    soma += A->values[inicioLinhaI] * A->values[inicioLinhaJ];
                    inicioLinhaI++;
                    inicioLinhaJ++;
                } else if (A->col_index[inicioLinhaI] < A->col_index[inicioLinhaJ]) {
                    inicioLinhaI++;
                } else {
                    inicioLinhaJ++;
                }
            }
            
            if (soma != 0) {
                C->values.push_back(soma);
                C->col_index.push_back(j);
                cont++;
            }
        }
        C->row_ptr.push_back(cont);
    }
    return;
}

void criaSimilaridadeCSR(matrizCSR *A, matrizCSR *C, matrizCSR *S) {
    S->row_ptr.push_back(0);
    int num_clientes = C->row_ptr.size() - 1;
    int cont = 0;

    for (int i=0; i < num_clientes; i++) {
        int totalCompras = A->row_ptr[i + 1] - A->row_ptr[i];

        for (int j = C->row_ptr[i]; j<C->row_ptr[i+1]; j++) {
            int vizinho = C->col_index[j];

            if (vizinho == i) {
                continue;
            }
            
            double similaridade = 1.0 - (double)C->values[j] / totalCompras;
            S->values.push_back(similaridade);
            S->col_index.push_back(vizinho);
            cont++;
        }
        S->row_ptr.push_back(cont);

    }
}

