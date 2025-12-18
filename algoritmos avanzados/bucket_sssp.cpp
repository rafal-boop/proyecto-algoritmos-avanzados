#include "algorithms.h"
#include <vector>
#include <climits>

const long long INF = LLONG_MAX;

/*
 Algoritmo SSSP experimental con orden parcial (bucket-based).
 Inspirado en enfoques sublogarítmicos.
*/
std::vector<long long> bucket_sssp(
    int n,
    int source,
    const std::vector<std::vector<std::pair<int, int>>>& adj,
    int maxWeight
) {
    std::vector<long long> dist(n, INF);

    int B = maxWeight * n / 10 + 1;
    std::vector<std::vector<int>> buckets(B);

    dist[source] = 0;
    buckets[0].push_back(source);

    int idx = 0;

    while (idx < B) {
        if (buckets[idx].empty()) {
            idx++;
            continue;
        }

        int u = buckets[idx].back();
        buckets[idx].pop_back();

        if (idx != dist[u]) continue;

        for (auto [v, w] : adj[u]) {
            long long nd = dist[u] + w;
            if (nd < dist[v] && nd < B) {
                dist[v] = nd;
                buckets[nd].push_back(v);
            }
        }
    }
    return dist;
}
