#pragma once
#include <cstddef>
#include <utility>
#include <vector>

using Vertex = std::size_t;
using Edge = std::pair<Vertex, Vertex>;
using Graph = std::vector<std::vector<Vertex>>;

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge>& edges);
std::vector<Vertex> shortestPathBFS(const Graph& graph, Vertex start, Vertex goal);
std::vector<Vertex> depthFirstOrder(const Graph& graph, Vertex start);