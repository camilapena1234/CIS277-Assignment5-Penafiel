#include "GraphSearch.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

constexpr Vertex A = 0, B = 1, C = 2, D = 3, E = 4, F = 5;
constexpr std::size_t kBuildings = 6;

char letter(Vertex v) {
    return static_cast<char>('A' + v);
}

void printCase(const std::string& title, const std::vector<Edge>& walkways,
               Vertex start, Vertex goal) {
    Graph campus = buildGraph(kBuildings, walkways);
    std::vector<Vertex> path = shortestPathBFS(campus, start, goal);
    std::vector<Vertex> order = depthFirstOrder(campus, start);

    std::cout << title << '\n';
    std::cout << "  BFS path " << letter(start) << " to " << letter(goal) << ": ";
    if (path.empty()) {
        std::cout << "Empty path (unreachable)";
    } else {
        for (std::size_t i = 0; i < path.size(); ++i) {
            if (i > 0) {
                std::cout << " -> ";
            }
            std::cout << letter(path[i]);
        }
        std::cout << " (" << path.size() - 1 << " walkways)";
    }
    std::cout << "\n  DFS order from " << letter(start) << ": ";
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << letter(order[i]);
    }
    std::cout << "\n\n";
}

}

int main() {
    const std::vector<Edge> original = {{A, B}, {A, C}, {B, D}, {C, E}, {D, E}, {E, F}};
    const std::vector<Edge> closedCE = {{A, B}, {A, C}, {B, D}, {D, E}, {E, F}};
    const std::vector<Edge> closedEF = {{A, B}, {A, C}, {B, D}, {C, E}, {D, E}};

    printCase("Case 1: Original campus, A to F", original, A, F);
    printCase("Case 2: C-E closed, A to F", closedCE, A, F);
    printCase("Case 3: E-F closed, A to F", closedEF, A, F);
    printCase("Case 4: Original campus, A to A", original, A, A);
    return 0;
}