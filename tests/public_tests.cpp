#include "GraphSearch.h"

#include <iostream>
#include <string_view>

int failures = 0;

void check(std::string_view name, bool passed)
{
    std::cout << (passed ? "PASS " : "FAIL ") << name << '\n';
    failures += !passed;
}

int main()
{
    const Graph campus = buildGraph(6, {{0, 1}, {0, 2}, {1, 3},
                                       {2, 4}, {3, 4}, {4, 5}});
    check("campus adjacency lists", campus == Graph{{1, 2}, {0, 3}, {0, 4},
                                                     {1, 4}, {2, 3, 5}, {4}});
    check("BFS campus path", shortestPathBFS(campus, 0, 5) ==
                             std::vector<Vertex>{0, 2, 4, 5});
    check("DFS campus visit order", depthFirstOrder(campus, 0) ==
                                   std::vector<Vertex>{0, 1, 3, 4, 2, 5});

    const Graph detour = buildGraph(6, {{4, 5}, {3, 4}, {0, 2}, {1, 3}, {0, 1}});
    check("BFS detour", shortestPathBFS(detour, 0, 5) ==
                        std::vector<Vertex>{0, 1, 3, 4, 5});
    check("DFS detour", depthFirstOrder(detour, 0) ==
                        std::vector<Vertex>{0, 1, 3, 4, 5, 2});

    const Graph disconnected = buildGraph(4, {{2, 0}, {0, 1}, {0, 2}, {2, 0}});
    check("sort, deduplicate, and retain isolated vertices",
          disconnected == Graph{{1, 2}, {0}, {0}, {}});
    check("unreachable goal", shortestPathBFS(disconnected, 0, 3).empty());
    check("start equals goal", shortestPathBFS(disconnected, 3, 3) ==
                               std::vector<Vertex>{3});
    check("DFS from isolated vertex", depthFirstOrder(disconnected, 3) ==
                                      std::vector<Vertex>{3});
    check("changed start and goal", shortestPathBFS(disconnected, 2, 1) ==
                                    std::vector<Vertex>{2, 0, 1});
    check("empty graph construction", buildGraph(0, {}).empty());

    return failures == 0 ? 0 : 1;
}
