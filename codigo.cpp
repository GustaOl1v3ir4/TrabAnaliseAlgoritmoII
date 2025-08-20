#include <iostream>     // Biblioteca padrão para entrada e saída
#include <fstream>      // Biblioteca para manipulação de arquivos
#include <sstream>      // Biblioteca para manipulação de strings e streams
#include <vector>       // Biblioteca para uso do contêiner vector
#include <list>         // Biblioteca para uso do contêiner list
#include <queue>        // Biblioteca para uso do contêiner queue
#include <string>       // Biblioteca para manipulação de strings
#include <unordered_map>// Biblioteca para uso do contêiner unordered_map
#include <unordered_set>// Biblioteca para uso do contêiner unordered_set
#include <algorithm>    // Biblioteca para funções de algoritmos, como sort
#include <set>          // Biblioteca para uso do contêiner set
#include <map>          // Biblioteca para uso do contêiner map
#include <limits>       // Biblioteca para obter limites numéricos

using namespace std;

// Estrutura para representar um nó (vértice e peso)
struct No {
    char vertice;   // Identificador do vértice
    int peso;       // Peso da aresta
    No(char v, int p) : vertice(v), peso(p) {} // Construtor do nó
};

// Classe para representar o grafo
class Grafo {
public:
    unordered_map<char, list<No>> listaAdj; // Lista de adjacência

    // Método para adicionar uma aresta ao grafo
    void adicionarAresta(char origem, char destino, int peso = 1, bool bidirecional = true) {
        listaAdj[origem].push_back(No(destino, peso)); // Adiciona o destino à lista de adjacência da origem
        if (bidirecional) {
            listaAdj[destino].push_back(No(origem, peso)); // Adiciona a origem à lista de adjacência do destino se bidirecional
        }
    }

    // Método para imprimir o grafo
    void imprimirGrafo() {
        for (auto const &par : listaAdj) { // Para cada par (vértice e lista de adjacência) no grafo
            cout << par.first << ": "; // Imprime o vértice
            for (auto const &no : par.second) { // Para cada nó na lista de adjacência
                cout << "(" << no.vertice << ", " << no.peso << ") "; // Imprime o vértice adjacente e o peso
            }
            cout << endl;
        }
    }

    // Método para busca em largura (BFS)
    void buscaLargura(char verticeInicial) {
        unordered_map<char, bool> visitado; // Mapa para marcar os vértices visitados
        queue<char> fila; // Fila para gerenciar os vértices a serem visitados
        visitado[verticeInicial] = true; // Marca o vértice inicial como visitado
        fila.push(verticeInicial); // Adiciona o vértice inicial à fila

        while (!fila.empty()) { // Enquanto houver vértices na fila
            char atual = fila.front(); // Pega o vértice na frente da fila
            fila.pop(); // Remove o vértice da fila
            cout << atual << " "; // Imprime o vértice visitado

            // Obter os vizinhos e ordená-los para manter a ordem lexicográfica
            vector<char> vizinhos;
            for (auto const &no : listaAdj[atual]) {
                vizinhos.push_back(no.vertice); // Adiciona cada vizinho à lista de vizinhos
            }
            sort(vizinhos.begin(), vizinhos.end()); // Ordena os vizinhos

            for (char vizinho : vizinhos) { // Para cada vizinho
                if (!visitado[vizinho]) { // Se o vizinho não foi visitado
                    visitado[vizinho] = true; // Marca o vizinho como visitado
                    fila.push(vizinho); // Adiciona o vizinho à fila
                }
            }
        }
        cout << endl;
    }

    // Método para busca em profundidade (DFS)
    void buscaProfundidade(char verticeInicial) {
        unordered_set<char> visitado; // Conjunto para marcar os vértices visitados
        buscaProfundidadeAux(verticeInicial, visitado); // Chama o método auxiliar
        cout << endl;
    }

private:
    // Método auxiliar para busca em profundidade (DFS)
    void buscaProfundidadeAux(char vertice, unordered_set<char> &visitado) {
        visitado.insert(vertice); // Marca o vértice como visitado
        cout << vertice << " "; // Imprime o vértice visitado

        // Obter os vizinhos e ordená-los para manter a ordem lexicográfica
        vector<char> vizinhos;
        for (const auto& no : listaAdj[vertice]) {
            vizinhos.push_back(no.vertice); // Adiciona cada vizinho à lista de vizinhos
        }
        sort(vizinhos.begin(), vizinhos.end()); // Ordena os vizinhos

        for (char vizinho : vizinhos) { // Para cada vizinho
            if (visitado.find(vizinho) == visitado.end()) { // Se o vizinho não foi visitado
                buscaProfundidadeAux(vizinho, visitado); // Chama o método auxiliar recursivamente
            }
        }
    }
};

// Função para ler o grafo de um arquivo
Grafo* lerGrafoDoArquivo(const string& nomeArquivo, bool isWeighted, bool bidirecional) {
    ifstream arquivo(nomeArquivo); // Abre o arquivo
    if (!arquivo.is_open()) { // Verifica se o arquivo foi aberto com sucesso
        cerr << "Não foi possível abrir o arquivo " << nomeArquivo << endl;
        exit(EXIT_FAILURE); // Encerra o programa em caso de erro
    }

    string linha;
    Grafo* grafo = new Grafo(); // Cria um novo grafo

    while (getline(arquivo, linha)) { // Lê cada linha do arquivo
        if (linha.empty() || linha.back() != ';') continue; // Ignora linhas vazias ou que não terminam com ';'
        linha.pop_back(); // Remove o ponto e vírgula do final da linha
        stringstream ss(linha);
        char origem, destino, delimitador;
        int peso = 1;
        ss >> origem >> delimitador >> destino; // Lê a origem e o destino
        if (isWeighted) {
                     ss >> delimitador >> peso; // Lê o peso se o grafo for ponderado
        }
        grafo->adicionarAresta(origem, destino, peso, bidirecional); // Adiciona a aresta ao grafo
    }

    arquivo.close(); // Fecha o arquivo
    return grafo; // Retorna o grafo
}

// Algoritmo de Dijkstra para encontrar o caminho mínimo
void dijkstra(Grafo* g, char inicio, char fim) {
    unordered_map<char, int> dist; // Mapa para armazenar a distância mínima de cada vértice a partir do vértice inicial
    unordered_map<char, char> prev; // Mapa para armazenar o vértice anterior no caminho mínimo
    set<pair<int, char>> pq; // Conjunto para representar a fila de prioridade (menor distância primeiro)

    // Inicializa as distâncias como infinito e o vértice anterior como nulo
    for (auto const &par : g->listaAdj) {
        dist[par.first] = numeric_limits<int>::max(); // Distância inicial é infinita
        prev[par.first] = 0; // Vértice anterior é nulo
    }

    dist[inicio] = 0; // A distância do vértice inicial para ele mesmo é zero
    pq.insert({0, inicio}); // Adiciona o vértice inicial à fila de prioridade

    while (!pq.empty()) { // Enquanto a fila de prioridade não estiver vazia
        char u = pq.begin()->second; // Pega o vértice com a menor distância
        pq.erase(pq.begin()); // Remove o vértice da fila de prioridade

        if (u == fim) break; // Se o vértice atual é o destino, termina a busca

        for (auto const &vizinho : g->listaAdj[u]) { // Para cada vizinho do vértice atual
            char v = vizinho.vertice;
            int peso = vizinho.peso;
            int alt = dist[u] + peso; // Calcula a distância alternativa

            if (alt < dist[v]) { // Se a distância alternativa é menor
                pq.erase({dist[v], v}); // Remove o vértice da fila de prioridade se ele estiver lá
                dist[v] = alt; // Atualiza a distância mínima
                prev[v] = u; // Atualiza o vértice anterior
                pq.insert({dist[v], v}); // Adiciona o vértice à fila de prioridade
            }
        }
    }

    // Exibe o caminho mínimo
    vector<char> caminho;
    for (char at = fim; at != 0; at = prev[at]) { // Reconstrói o caminho a partir do vértice final
        caminho.push_back(at);
    }
    reverse(caminho.begin(), caminho.end()); // Inverte o caminho para obter a ordem correta

    cout << "Caminho mínimo de " << inicio << " a " << fim << ": ";
    for (char v : caminho) { // Exibe cada vértice no caminho
        cout << v << " ";
    }
    cout << endl;
    cout << "Custo: " << dist[fim] << endl; // Exibe o custo total do caminho
}

int main() {
    // Lê os grafos dos arquivos
    Grafo* g1 = lerGrafoDoArquivo("g1.txt", false, true);  // Bidirecional
    Grafo* g2 = lerGrafoDoArquivo("g2.txt", false, false); // Orientado
    Grafo* g3 = lerGrafoDoArquivo("g3.txt", true, true);   // Bidirecional e ponderado

    // Exibe o grafo G1 e realiza a busca em largura
    cout << "Grafo G1:" << endl;
    g1->imprimirGrafo();
    cout << "Busca em largura:" << endl;
    g1->buscaLargura('b');

    // Exibe o grafo G2 e realiza a busca em profundidade
    cout << "Grafo G2:" << endl;
    g2->imprimirGrafo();
    cout << "Busca em profundidade:" << endl;
    g2->buscaProfundidade('a');

    // Exibe o grafo G3 e realiza o algoritmo de Dijkstra
    cout << "Grafo G3:" << endl;
    g3->imprimirGrafo();
    dijkstra(g3, 'x', 't');

    // Libera a memória dos grafos
    delete g1;
    delete g2;
    delete g3;

    return 0;
}
   

