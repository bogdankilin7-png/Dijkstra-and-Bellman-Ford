#include <iostream>
#include <vector>
#include <queue>
#include <random>
#include <chrono>
#include <fstream>
#include <limits>
#include <iomanip>
using namespace std;
random_device rd;
vector<int> dijkstra(int n, vector<vector<pair<int, int>>>& g, int s) {
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[s] = 0;
    pq.push({ 0, s });
    vector<bool> marker(n, false);
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (marker[u]) continue;
        marker[u] = true;
        for (auto [v, w] : g[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({ dist[v], v });
            }
        }
    }
    return dist;
}
vector<int> bellman_ford(int n, vector<vector<pair<int, int>>>& g, int s) {
    vector<int> dist(n, INT_MAX);
    dist[s] = 0;
    bool marker = false;
    for (int i = 0; i < n; i++) {
        marker = false;
        for (int u = 0; u < n; u++) {
            if (dist[u] == INT_MAX) continue;
            for (auto [v, w] : g[u]) {
                if (dist[u] + w < dist[v]) {
                    if (i == n - 1) return {};
                    dist[v] = dist[u] + w;
                    marker = true;
                }
            }
        }
        if (!marker) break;
    }
    return dist;
}
vector<vector<pair<int, int>>> generate_graph(int n, int m, mt19937& rng) {
    vector<vector<pair<int, int>>> g(n);
    uniform_int_distribution<int> vdist(0, n - 1);
    uniform_int_distribution<int> wdist(1, 100);
    for (int i = 0; i < m; ++i) {
        int u = vdist(rng);
        int v = vdist(rng);
        if (u == v) {
            i--;
            continue;
        }
        int w = wdist(rng);
        g[u].push_back({ v, w });
    }
    return g;
}
vector<vector<pair<int, int>>> generate_dense(int n, double density, mt19937& rng) {
    vector<vector<pair<int, int>>> g(n);
    uniform_int_distribution<int> wdist(1, 100);
    uniform_real_distribution<double> U(0.0, 1.0);
    for (int u = 0; u < n; ++u)
        for (int v = 0; v < n; ++v)
            if (u != v && U(rng) < density)
                g[u].push_back({ v, wdist(rng) });
    return g;
}
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    vector<int> sparse_sizes = {100, 200, 500, 1000, 2000, 5000};
    vector<int> dense_sizes = {100, 200, 500, 1000, 2000, 5000};
    double density = 0.25;
    int samples = 200;
    mt19937 rng(rd());
    ofstream csv("results.csv");
    csv << "type;V;E;Dijkstra_ms;BellmanFord_ms\n";
    /*csv << fixed << setprecision(4);*/
    for (int n : sparse_sizes) {
        int m = 4 * n;
        double sumD = 0.0, sumB = 0.0;
        int valid = 0;
        for (int s_idx = 0; s_idx < samples; s_idx++) {
            auto g = generate_graph(n, m, rng);
            auto t1 = chrono::high_resolution_clock::now();
            auto dres = dijkstra(n, g, 0);
            auto t2 = chrono::high_resolution_clock::now();
            auto t3 = chrono::high_resolution_clock::now();
            auto bres = bellman_ford(n, g, 0);
            auto t4 = chrono::high_resolution_clock::now();
            sumD += chrono::duration<double, milli>(t2 - t1).count();
            sumB += chrono::duration<double, milli>(t4 - t3).count();
            valid++;
        }
        double avgD = sumD / valid;
        double avgB = sumB / valid;
        csv << "sparse;" << n << ";" << m << ";" << avgD << ";" << avgB << "\n";
    }
    for (int n : dense_sizes) {
        double sumD = 0.0, sumB = 0.0;
        long long sumE = 0;
        int valid = 0;
        for (int s_idx = 0; s_idx < samples; s_idx++) {
            auto g = generate_dense(n, density, rng);
            int m = 0;
            for (auto& adj : g) m += adj.size();
            sumE += m;
            auto t1 = chrono::high_resolution_clock::now();
            auto dres = dijkstra(n, g, 0);
            auto t2 = chrono::high_resolution_clock::now();
            auto t3 = chrono::high_resolution_clock::now();
            auto bres = bellman_ford(n, g, 0);
            auto t4 = chrono::high_resolution_clock::now();
            sumD += chrono::duration<double, milli>(t2 - t1).count();
            sumB += chrono::duration<double, milli>(t4 - t3).count();
            valid++;
        }
        double avgD = sumD / valid;
        double avgB = sumB / valid;
        long long avgE = sumE / valid;
        csv << "dense;" << n << ";" << avgE << ";" << avgD << ";" << avgB << "\n";
    }
    csv.close();
    return 0;
}