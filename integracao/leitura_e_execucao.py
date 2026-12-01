import sistema_de_recomendacao 
import sys
import time

def ler_arquivo(caminho_arquivo):
    with open(caminho_arquivo, 'r') as arquivo:
        dados = arquivo.readlines()
    Clientes = []
    Produtos = []
    ComprasClientes = []
    ClienteMap = {}
    ProdutoMap = {}  

    
    

    for linha in dados[1:]:
            l = linha.strip().split(",",3)
            if len(l) < 4:
                continue
            
            cod_cliente = (l[1])
            cod_produto = (l[2])
            nomeProduto = l[3].strip()


            if cod_cliente not in ClienteMap:
                ClienteMap[cod_cliente] = len(Clientes)
                Clientes.append(cod_cliente)
                ComprasClientes.append([])



            if cod_produto not in ProdutoMap:
                ProdutoMap[cod_produto] = len(Produtos)
                Produtos.append(nomeProduto )

            i = ClienteMap[cod_cliente]
            j = ProdutoMap[cod_produto]
            if j not in ComprasClientes[i]:
                ComprasClientes[i].append(j)

    return Clientes, Produtos, ComprasClientes, ClienteMap, ProdutoMap

def teste1(Produtos, ComprasClientes, ClienteMap):
    
    for k in range(3):
        codigo = input("Codigo do cliente: ")
        
        if codigo not in ClienteMap:
            print("Cliente nao encontrado")
            continue

        indice = ClienteMap[codigo]
        print(f"Produtos comprados pelo cliente {codigo}:")
        
        for p in ComprasClientes[indice]:
            print(f"- {Produtos[p]}")



def teste2(Clientes, Produtos, ComprasClientes, ClienteMap, algoritmo):
    
    if algoritmo == 2:
        print("Neste teste use o algoritmo 0 ou 1")
        return

    S = sistema_de_recomendacao.calcular_similaridade(ComprasClientes, len(Produtos), algoritmo)

    for k in range(3):
        
        codigo = input("Codigo do cliente: ")
        
        if codigo not in ClienteMap:
            print("Cliente nao encontrado")
            continue

        i = ClienteMap[codigo]
        melhor = -1
        menor = 1.0
        
        
        for j in range(len(S)):
            if j != i and S[i][j] < menor:
                menor = S[i][j]
                melhor = j

        
        if melhor == -1:
            print("Nenhum cliente similar")
            continue
        
        
        print(f"Cliente mais similar: {Clientes[melhor]} (similaridade {menor:.4f})")



def teste3(Produtos, ComprasClientes, ClienteMap, algoritmo):
    
    for k in range(3):
        codigo = input("Codigo do cliente: ")
        
        if codigo not in ClienteMap:
            print("Cliente nao encontrado")
            continue

        i = ClienteMap[codigo]
        recomendados = sistema_de_recomendacao.recomendar_produtos(
            ComprasClientes, len(Produtos), i, 10, algoritmo)

        print(f"Produtos recomendados para {codigo}:")
        numero = 1
        
        for p in recomendados:
            print(f"{numero}. {Produtos[p]}")
            numero = numero + 1



def teste4(Produtos, ComprasClientes):
    tamanhos = [100, 200, 400, 800]
    print(f"{'clientes':>8} {'padrao (s)':>12} {'adaptado (s)':>14} {'diferentes':>11}")

    for n in tamanhos:
        
        if n > len(ComprasClientes):
            n = len(ComprasClientes)
        parte = ComprasClientes[:n]

        inicio = time.process_time()
        S0 = sistema_de_recomendacao.calcular_similaridade(parte, len(Produtos), 0)
        fim = time.process_time()
        tempoPadrao = fim - inicio

        inicio = time.process_time()
        S1 = sistema_de_recomendacao.calcular_similaridade(parte, len(Produtos), 1)
        fim = time.process_time()
        tempoAdaptado = fim - inicio

        diferentes = 0
        
        for i in range(n):
            
            for j in range(n):
                
                if S0[i][j] != S1[i][j]:
                    diferentes = diferentes + 1

        print(f"{n:>8} {tempoPadrao:>12.4f} {tempoAdaptado:>14.4f} {diferentes:>11}")


def main():
    if len(sys.argv) < 3:
        print("Uso: python leitura_e_execucao.py <arquivo.csv> <numero do teste (1-4)> [algoritmo (0, 1 ou 2)]")
        return

    arquivo = sys.argv[1]
    teste = int(sys.argv[2])
    algoritmo = 0
    if len(sys.argv) >= 4:
        algoritmo = int(sys.argv[3])

    Clientes, Produtos, ComprasClientes, ClienteMap, ProdutoMap = ler_arquivo(arquivo)

    if teste == 1:
        teste1(Produtos, ComprasClientes, ClienteMap)
    
    elif teste == 2:
        teste2(Clientes, Produtos, ComprasClientes, ClienteMap, algoritmo)
    
    elif teste == 3:
        teste3(Produtos, ComprasClientes, ClienteMap, algoritmo)
    
    elif teste == 4:
        teste4(Produtos, ComprasClientes)
    else:
        print("Erro: o numero deve estar entre 1-4")


if __name__ == "__main__":
    main()
