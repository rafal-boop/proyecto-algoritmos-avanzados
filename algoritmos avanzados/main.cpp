#include <iostream>
#include <vector>
#include <utility>
#include <random>
#include <chrono>
#include "algorithms.h"

using namespace std;

vector<vector<pair<int, int>>> generate_graph(
    int n, int m, int maxW
) {
    vector<vector<pair<int, int>>> adj(n);
    mt19937 gen(12345); // Semilla fija para reproducibilidad
    uniform_int_distribution<> node(0, n - 1);
    uniform_int_distribution<> weight(1, maxW);

    for (int i = 0; i < m; i++) {
        int u = node(gen);
        int v = node(gen);
        if (u != v) {
            adj[u].push_back({ v, weight(gen) });
        }
    }
    return adj;
}

int main() {
    int n = 20000;     // Número de nodos
    int m = 100000;     // Número de aristas
    int maxW = 100;     // Peso máximo
    int source = 0;

    cout << "Generando grafo...\n";
    auto adj = generate_graph(n, m, maxW);

    cout << "Ejecutando Dijkstra...\n";
    auto start = chrono::high_resolution_clock::now();
    auto d1 = dijkstra(n, source, adj);
    auto end = chrono::high_resolution_clock::now();
    cout << "Dijkstra: "
        << chrono::duration<double, milli>(end - start).count()
        << " ms\n";

    cout << "Ejecutando Bucket-SSSP...\n";
    start = chrono::high_resolution_clock::now();
    auto d2 = bucket_sssp(n, source, adj, maxW);
    end = chrono::high_resolution_clock::now();
    cout << "Bucket-SSSP: "
        << chrono::duration<double, milli>(end - start).count()
        << " ms\n";

    return 0;
}
