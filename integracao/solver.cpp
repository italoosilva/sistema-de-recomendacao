#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <vector>

#include "ListaCompras.h"
#include "MatrizSimilaridade.h"
#include "recomendacao.h"
#include "CSR.h"

using namespace std;
namespace py = pybind11;

Lista montarLista(const vector<list<int>> &compras, int numProdutos) {
    Lista lista;
    lista.clientes.assign(compras.size(), "");
    lista.produtos.assign(numProdutos, "");
    lista.comprasCliente = compras;
    return lista;
}


vector<vector<double>> calcularSimilaridadePy(const vector<list<int>> &compras, int numProdutos, int algoritmo) {
    Lista lista = montarLista(compras, numProdutos);

    MatrizSimilaridade matriz;
    CalcularSimilaridade(&matriz, &lista, algoritmo);

    return matriz.Similaridade;
}


vector<int> recomendarProdutosPy(const vector<list<int>> &compras, int numProdutos, int cliente, int k, int algoritmo) {
    Lista lista = montarLista(compras, numProdutos);

    MatrizSimilaridade matriz;
    CalcularSimilaridade(&matriz, &lista, algoritmo);

    vector<Produto> ranking = recomendarProdutos(&matriz, &lista, cliente, k);

    vector<int> produtos;
    for (Produto p : ranking) {
        produtos.push_back(p.produto);
    }
    return produtos;
}



PYBIND11_MODULE(sistema_de_recomendacao, m) {
 m.doc() = "Sistema de Recomendacao - integracao Python-C++";

 m.def("calcular_similaridade", 
    &calcularSimilaridadePy,
    py::arg("compras"),
    py::arg("num_produtos"),
    py::arg("algoritmo") = 0);

m.def("recomendar_produtos", 
    &recomendarProdutosPy,
    py::arg("compras"),
    py::arg("num_produtos"),
    py::arg("cliente"),
    py::arg("k"),
    py::arg("algoritmo") = 0);

}