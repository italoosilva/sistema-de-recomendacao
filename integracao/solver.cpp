#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <vector>

#include "ListaCompras.h"
#include "MatrizSimilaridade.h"
#include "recomendacao.h"
#include "CSR.h"

using namespace std;
namespace py = pybind11;

Lista montarLista(const vector<list<int>> &compras, const vector<string> &produtos) {
    Lista lista;
    lista.clientes.resize(compras.size());
    lista.produtos.resize(produtos.size());
    lista.comprasCliente = compras;
    return lista;
}


vector<vector<double>> calcularSimilaridadePy(const vector<list<int>> &compras, const vector<string> &produtos, int algoritmo) {
    Lista lista = montarLista(compras, produtos);

    MatrizSimilaridade matriz;
    CalcularSimilaridade(&matriz, &lista, algoritmo);

    return matriz.Similaridade;
}


vector<int> recomendarProdutosPy(const vector<list<int>> &compras, const vector<string> &produtos, int cliente, int k, int algoritmo) {
    Lista lista = montarLista(compras, produtos);

    MatrizSimilaridade matriz;
    CalcularSimilaridade(&matriz, &lista, algoritmo);

    vector<Produto> ranking = recomendarProdutos(&matriz, &lista, cliente, k);

    vector<int> ind_produtos;
    for (Produto p : ranking) {
        ind_produtos.push_back(p.produto);
    }
    return ind_produtos;
}



PYBIND11_MODULE(sistema_de_recomendacao, m) {
 m.doc() = "Sistema de Recomendacao - integracao Python-C++";

 m.def("calcular_similaridade", 
    &calcularSimilaridadePy,
    py::arg("compras"),
    py::arg("produtos"),
    py::arg("algoritmo") = 0);

m.def("recomendar_produtos", 
    &recomendarProdutosPy,
    py::arg("compras"),
    py::arg("produtos"),
    py::arg("cliente"),
    py::arg("k"),
    py::arg("algoritmo") = 0);

}