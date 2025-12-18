#pragma once
#include <vector>
#include <utility>

std::vector<long long> dijkstra(
    int n,
    int source,
    const std::vector<std::vector<std::pair<int, int>>>& adj
);

std::vector<long long> bucket_sssp(
    int n,
    int source,
    const std::vector<std::vector<std::pair<int, int>>>& adj,
    int maxWeight
);
