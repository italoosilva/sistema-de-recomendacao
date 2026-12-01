#include <stdio.h>
#include "MatrizSimilaridade.h"

using namespace std;

void converteDensaParaCSR(vector<vector<int>> &A, matrizCSR *csr) {
    int n = A.size();
    int m = 0;
    if (n > 0) {
        m = A[0].size();
    }
    int cont = 0;

    csr->row_ptr.push_back(0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (A[i][j] != 0) {
                csr->values.push_back(A[i][j]);
                csr->col_index.push_back(j);
                cont++;
            }
        }
        csr->row_ptr.push_back(cont);
    }
}

int CalcularSimilaridade(MatrizSimilaridade *matriz, Lista *listaCompras, int algoritmo) {
    int numClientes = listaCompras->clientes.size();
    int numProdutos = listaCompras->produtos.size();

    matriz->numClientes = numClientes;
    matriz->algoritmo = algoritmo;

        if (algoritmo == 2) {
        matrizCSR csrA;
        matrizCSR csrC;
        matriz->S = matrizCSR();
        
        vector<vector<int>> densa = criaComprasDensa(listaCompras);
        criaComprasCSR(listaCompras, densa, &csrA);;
        criaInterseccaoCSR(&csrA, &csrC);
        criaSimilaridadeCSR(&csrA, &csrC, &matriz->S);
        return 1;
    }

    vector<vector<int>> A(numClientes, vector<int>(numProdutos, 0));

    for (int i = 0; i < numClientes; i++) {
        for (int p : listaCompras->comprasCliente[i]) {
            A[i][p] = 1;
        }
    }

    vector<vector<int>> C(numClientes, vector<int>(numClientes, 0));

    if (algoritmo == 0) {
        vector<vector<int>> B(numProdutos, vector<int>(numClientes, 0));
        for (int i = 0; i < numClientes; i++) {
            for (int j = 0; j < numProdutos; j++) {
                B[j][i] = A[i][j];
            }
        }
        for (int i = 0; i < numClientes; i++) {
            for (int j = 0; j < numClientes; j++) {
                for (int k = 0; k < numProdutos; k++) {
                    C[i][j] += A[i][k] * B[k][j];
                }
            }
        }
    } else {
        for (int i = 0; i < numClientes; i++) {
            for (int j = i; j < numClientes; j++) {
                int soma = 0;
                for (int k = 0; k < numProdutos; k++) {
                    soma += A[i][k] * A[j][k];
                }
                C[i][j] = soma;
                C[j][i] = soma;
            }
        }
    }

    matriz->Similaridade = vector<vector<double>>(numClientes, vector<double>(numClientes, 0.0));
    for (int i = 0; i < numClientes; i++) {
        for (int j = 0; j < numClientes; j++) {
            if (C[i][i] == 0) {
                matriz->Similaridade[i][j] = 1.0;
            } else {
                matriz->Similaridade[i][j] = 1.0 - (double) C[i][j] / C[i][i];
            }
        }
    }
    return 1;
}

double SimilaridadeClientes(MatrizSimilaridade *matriz, int cliente1, int cliente2) {
    int n = matriz->numClientes;
    if (cliente1 < 0 || cliente1 >= n || cliente2 < 0 || cliente2 >= n) {
        return -1.0;
    }

    if (matriz->algoritmo == 2) {
        if (cliente1 == cliente2) {
            return 0.0;
        }
        for (int i = matriz->S.row_ptr[cliente1]; i < matriz->S.row_ptr[cliente1 + 1]; i++) {
            if (matriz->S.col_index[i] == cliente2) {
                return matriz->S.values[i];
            }
        }
        return 1.0;
    }

    return matriz->Similaridade[cliente1][cliente2];
}

int ClienteSimilar(MatrizSimilaridade *matriz, int cliente) {
    int n = matriz->numClientes;
    if (cliente < 0 || cliente >= n) {
        return -1;
    }

    int melhor = -1;
    double menor = 1.0;

    if (matriz->algoritmo == 2) {
        for (int i = matriz->S.row_ptr[cliente]; i < matriz->S.row_ptr[cliente + 1]; i++) {
            if (matriz->S.values[i] < menor) {
                menor = matriz->S.values[i];
                melhor = matriz->S.col_index[i];
            }
        }
        return melhor;
    }

    for (int i = 0; i < n; i++) {
        if (i != cliente) {
            double similar = SimilaridadeClientes(matriz, cliente, i);
            if (similar < menor) {
                menor = similar;
                melhor = i;
            }
        }
    }
    return melhor;
}
