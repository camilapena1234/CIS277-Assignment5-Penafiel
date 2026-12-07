#include "GraphSearch.h"

#include <algorithm>
#include <queue>

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge>& edges) {
    Graph graph(vertexCount);

    for (const Edge& edge : edges) {
        graph[edge.first].push_back(edge.second);
        graph[edge.second].push_back(edge.first);
    }

    for (std::vector<Vertex>& neighbors : graph) {
        std::sort(neighbors.begin(), neighbors.end());
        neighbors.erase(std::unique(neighbors.begin(), neighbors.end()),
                        neighbors.end());
    }
    return graph;
}

std::vector<Vertex> shortestPathBFS(const Graph& graph, Vertex start, Vertex goal) {
    if (start == goal) {
        return {start};
    }

    std::vector<bool> visited(graph.size(), false);
    std::vector<Vertex> parent(graph.size(), start);
    std::queue<Vertex> pending;

    visited[start] = true;
    pending.push(start);

    bool found = false;
    while (!pending.empty() && !found) {
        Vertex current = pending.front();
        pending.pop();

        for (Vertex next : graph[current]) {
            if (!visited[next]) {
                visited[next] = true;
                parent[next] = current;
                pending.push(next);
                if (next == goal) {
                    found = true;
                    break;
                }
            }
        }
    }

    if (!found) {
        return {};
    }

    std::vector<Vertex> path;
    for (Vertex v = goal; v != start; v = parent[v]) {
        path.push_back(v);
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}

namespace {

void dfsHelper(const Graph& graph, Vertex current, std::vector<bool>& visited,
               std::vector<Vertex>& order) {
    visited[current] = true;
    order.push_back(current);

    for (Vertex next : graph[current]) {
        if (!visited[next]) {
            dfsHelper(graph, next, visited, order);
        }
    }
}

}

std::vector<Vertex> depthFirstOrder(const Graph& graph, Vertex start) {
    std::vector<bool> visited(graph.size(), false);
    std::vector<Vertex> order;
    dfsHelper(graph, start, visited, order);
    return order;
}