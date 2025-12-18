#include "algorithms.h"
#include <queue>
#include <climits>

const long long INF = LLONG_MAX;

std::vector<long long> dijkstra(
    int n,
    int source,
    const std::vector<std::vector<std::pair<int, int>>>& adj
) {
    std::vector<long long> dist(n, INF);

    std::priority_queue<
        std::pair<long long, int>,
        std::vector<std::pair<long long, int>>,
        std::greater<>
    > pq;

    dist[source] = 0;
    pq.push({ 0, source });

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;

        for (auto [v, w] : adj[u]) {
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                pq.push({ dist[v], v });
            }
        }
    }
    return dist;
}
