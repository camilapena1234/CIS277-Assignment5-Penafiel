#include "GraphSearch.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

int passed = 0;
int failed = 0;

void check(const std::string& name, bool condition) {
    if (condition) {
        ++passed;
        std::cout << "  PASS: " << name << '\n';
    } else {
        ++failed;
        std::cout << "  FAIL: " << name << '\n';
    }
}

using Path = std::vector<Vertex>;
constexpr Vertex A = 0, B = 1, C = 2, D = 3, E = 4, F = 5, G = 6;

const std::vector<Edge> kOriginal = {{A, B}, {A, C}, {B, D}, {C, E}, {D, E}, {E, F}};

void testBuildOriginal() {
    std::cout << "Test 1: build original campus\n";
    Graph g = buildGraph(6, kOriginal);
    check("6 rows", g.size() == 6);
    check("A: B C", g[A] == Path({B, C}));
    check("B: A D", g[B] == Path({A, D}));
    check("C: A E", g[C] == Path({A, E}));
    check("D: B E", g[D] == Path({B, E}));
    check("E: C D F", g[E] == Path({C, D, F}));
    check("F: E", g[F] == Path({E}));
}

void testBuildDuplicates() {
    std::cout << "Test 2: repeated and reversed edges\n";
    Graph g = buildGraph(4, {{3, 0}, {0, 3}, {0, 1}, {1, 0}, {0, 1}, {2, 0}});
    check("vertex 0: 1 2 3", g[0] == Path({1, 2, 3}));
    check("vertex 1: 0", g[1] == Path({0}));
    check("vertex 2: 0", g[2] == Path({0}));
    check("vertex 3: 0", g[3] == Path({0}));
}

void testEmptyAndIsolated() {
    std::cout << "Test 3: empty graph and isolated vertex\n";
    Graph empty = buildGraph(0, {});
    check("empty graph has 0 rows", empty.empty());

    Graph g = buildGraph(3, {{0, 1}});
    check("isolated vertex 2 has an empty row", g.size() == 3 && g[2].empty());
    check("BFS to isolated vertex is empty", shortestPathBFS(g, 0, 2).empty());
    check("DFS from isolated vertex is just itself", depthFirstOrder(g, 2) == Path({2}));
    check("DFS from 0 skips unreachable 2", depthFirstOrder(g, 0) == Path({0, 1}));
}

void testOriginal() {
    std::cout << "Test 4: original campus A to F\n";
    Graph g = buildGraph(6, kOriginal);
    check("BFS A C E F", shortestPathBFS(g, A, F) == Path({A, C, E, F}));
    check("3 walkways", shortestPathBFS(g, A, F).size() - 1 == 3);
    check("DFS A B D E C F", depthFirstOrder(g, A) == Path({A, B, D, E, C, F}));
}

void testClosedCE() {
    std::cout << "Test 5: C-E closed\n";
    Graph g = buildGraph(6, {{A, B}, {A, C}, {B, D}, {D, E}, {E, F}});
    check("BFS A B D E F", shortestPathBFS(g, A, F) == Path({A, B, D, E, F}));
    check("DFS A B D E F C", depthFirstOrder(g, A) == Path({A, B, D, E, F, C}));
}

void testClosedEF() {
    std::cout << "Test 6: E-F closed\n";
    Graph g = buildGraph(6, {{A, B}, {A, C}, {B, D}, {C, E}, {D, E}});
    check("BFS empty (unreachable)", shortestPathBFS(g, A, F).empty());
    check("DFS A B D E C", depthFirstOrder(g, A) == Path({A, B, D, E, C}));
}

void testStartIsGoal() {
    std::cout << "Test 7: A to A\n";
    Graph g = buildGraph(6, kOriginal);
    check("BFS is just A", shortestPathBFS(g, A, A) == Path({A}));
    check("DFS A B D E C F", depthFirstOrder(g, A) == Path({A, B, D, E, C, F}));
}

void testReverseEndpoints() {
    std::cout << "Test 8: changed endpoints, F to A\n";
    Graph g = buildGraph(6, kOriginal);
    check("BFS F E C A", shortestPathBFS(g, F, A) == Path({F, E, C, A}));
    check("DFS F E C A B D", depthFirstOrder(g, F) == Path({F, E, C, A, B, D}));
}

void testShortcutAndIsolated() {
    std::cout << "Test 9: shortcut A-F plus isolated G\n";
    std::vector<Edge> edges = kOriginal;
    edges.push_back({F, A});
    Graph g = buildGraph(7, edges);
    check("A: B C F", g[A] == Path({B, C, F}));
    check("BFS A F (1 walkway)", shortestPathBFS(g, A, F) == Path({A, F}));
    check("DFS A B D E C F", depthFirstOrder(g, A) == Path({A, B, D, E, C, F}));
    check("BFS A to G empty", shortestPathBFS(g, A, G).empty());
    check("DFS from A never reaches G", depthFirstOrder(g, A).size() == 6);
}

void testGraphUnchanged() {
    std::cout << "Test 10: graph unchanged by searches\n";
    Graph g = buildGraph(6, kOriginal);
    Graph copy = g;
    Path first = shortestPathBFS(g, A, F);
    Path order1 = depthFirstOrder(g, A);
    Path second = shortestPathBFS(g, A, F);
    Path order2 = depthFirstOrder(g, A);
    check("graph equal to copy", g == copy);
    check("BFS repeat matches", first == second);
    check("DFS repeat matches", order1 == order2);
}

}

int main() {
    testBuildOriginal();
    testBuildDuplicates();
    testEmptyAndIsolated();
    testOriginal();
    testClosedCE();
    testClosedEF();
    testStartIsGoal();
    testReverseEndpoints();
    testShortcutAndIsolated();
    testGraphUnchanged();

    std::cout << "\nResults: " << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}