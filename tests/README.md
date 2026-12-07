# CIS-277 Assignment 5: Campus Graph Search with BFS and DFS

## Student
Camila Penafiel — CIS-277-B010, Fall 2026

## Design

### Initial Plan
- **Pair to neighbors:** for each walkway `(u, v)`, add `v` to row `u` and `u` to row `v`, because walkways are two-way. After all pairs are added, sort each row and remove repeats so neighbors are in ascending order and listed once.
- **What goes in the BFS queue:** vertex IDs (`std::queue<Vertex>`). Start with the start vertex. Each step takes the front vertex and adds its unvisited neighbors to the back.
- **When to record a parent:** when a neighbor is discovered for the first time, which is the moment it is marked visited and pushed into the queue. A vertex's parent is never overwritten.
- **Building the path:** follow parents back from the goal to the start, then reverse. If the goal was never discovered, return an empty vector. If start equals goal, return just that vertex.
- **Where DFS returns when a branch ends:** when the recursive call for a vertex has no unvisited neighbors left, it returns to the call that visited it (its caller), and that caller continues with its next neighbor in ascending order.

**Changes after the plan:** BFS stops as soon as the goal is discovered instead of emptying the whole queue. The goal's parent is already saved at that point, so the path is the same.

### Campus Graph

Buildings A=0, B=1, C=2, D=3, E=4, F=5. Walkways: A-B, A-C, B-D, C-E, D-E, E-F.
```
   A --- B
   |     |
   C     D
    \   /
      E
      |
      F
```

Adjacency list (ascending):

| Vertex | Neighbors |
|---|---|
| A (0) | B, C |
| B (1) | A, D |
| C (2) | A, E |
| D (3) | B, E |
| E (4) | C, D, F |
| F (5) | E |

### Predictions (before running)

**BFS from A to F, queue trace:**

| Step | Process | Newly discovered (parent) | Queue after |
|---|---|---|---|
| start | — | A | [A] |
| 1 | A | B (A), C (A) | [B, C] |
| 2 | B | D (B) | [C, D] |
| 3 | C | E (C) | [D, E] |
| 4 | D | none (B and E already marked) | [E] |
| 5 | E | F (E) | [F] → goal found |

Parents: F→E, E→C, C→A, so the **predicted BFS path is A → C → E → F (3 walkways)**.

**DFS from A (neighbors in ascending order):**
1. `dfs(A)` records A and goes to B.
2. `dfs(B)` records B, skips A, and goes to D.
3. `dfs(D)` records D, skips B, and goes to E.
4. `dfs(E)` records E and goes to C (its first neighbor).
5. `dfs(C)` records C. Both of its neighbors, A and E, are already marked, so **`dfs(C)` is the first call to finish**.
6. **`dfs(E)` resumes**, skips D, and goes to F.
7. `dfs(F)` records F and finishes. Then E, D, B, and A finish in turn.

**Predicted DFS order: A, B, D, E, C, F.**

| Case | Predicted BFS path | Predicted DFS order |
|---|---|---|
| Original, A to F | A → C → E → F (3) | A, B, D, E, C, F |
| C–E closed, A to F | A → B → D → E → F (4) | A, B, D, E, F, C |
| E–F closed, A to F | empty | A, B, D, E, C |
| Original, A to A | A (0) | A, B, D, E, C, F |

### Actual Results (from `campus_search`)

| Case | Actual BFS path | Actual DFS order | Match? |
|---|---|---|---|
| Original, A to F | A → C → E → F (3 walkways) | A, B, D, E, C, F | Yes |
| C–E closed, A to F | A → B → D → E → F (4 walkways) | A, B, D, E, F, C | Yes |
| E–F closed, A to F | Empty path (unreachable) | A, B, D, E, C | Yes |
| Original, A to A | A (0 walkways) | A, B, D, E, C, F | Yes |

## How to Compile
From the repository root, with a C++23 compiler (I used g++ 16.2.0 from MSYS2 on Windows):
```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp GraphSearch.cpp -o student_tests
```

## How to Run
Windows PowerShell:
```
.\campus_search.exe
.\student_tests.exe
python validate.py
```
macOS/Linux:
```
./campus_search
./student_tests
python3 validate.py
```

## Tests and Results

`tests/student_tests.cpp` has its own `main`. Final run: **35 passed, 0 failed.**

| # | Input | Expected | Actual | Pass/Fail |
|---|---|---|---|---|
| 1 | Build original campus (6 vertices) | A:[B,C] B:[A,D] C:[A,E] D:[B,E] E:[C,D,F] F:[E] | same | Pass |
| 2 | 4 vertices, edges (3,0),(0,3),(0,1),(1,0),(0,1),(2,0) — repeated and reversed | 0:[1,2,3] 1:[0] 2:[0] 3:[0] | same | Pass |
| 3 | Empty graph (0 vertices); 3 vertices with only edge 0-1 | empty graph has 0 rows; vertex 2 has an empty row; BFS 0→2 empty; DFS from 2 = [2]; DFS from 0 = [0,1] | same | Pass |
| 4 | Original campus, A to F | BFS A,C,E,F (3 walkways); DFS A,B,D,E,C,F | same | Pass |
| 5 | C–E closed, A to F | BFS A,B,D,E,F; DFS A,B,D,E,F,C | same | Pass |
| 6 | E–F closed, A to F | BFS empty; DFS A,B,D,E,C | same | Pass |
| 7 | Original campus, A to A | BFS [A]; DFS A,B,D,E,C,F | same | Pass |
| 8 (my own) | Original campus, **F to A** (changed endpoints) | BFS F,E,C,A; DFS F,E,C,A,B,D | same | Pass |
| 9 (my own) | Original + shortcut **F–A** (listed reversed) + isolated building **G** | A:[B,C,F]; BFS A,F (1 walkway); DFS A,B,D,E,C,F; BFS A→G empty; DFS from A has 6 vertices | same | Pass |
| 10 | Run BFS and DFS twice on the same graph | graph equal to a saved copy; repeated results identical | same | Pass |

**Why test 8 matters:** starting from F changes which neighbor each vertex is discovered from. E discovers C and D at the same time, and C (the lower ID) reaches A first, so the path is F, E, C, A and not F, E, D, B, A.

### Public Validator Results
PASS campus adjacency lists
PASS BFS campus path
PASS DFS campus visit order
PASS BFS detour
PASS DFS detour
PASS sort, deduplicate, and retain isolated vertices
PASS unreachable goal
PASS start equals goal
PASS DFS from isolated vertex
PASS changed start and goal
PASS empty graph construction

## Analysis Questions

**1. Why does C remain ahead of D after BFS processes B? How does this affect the parent of E?**
C and D enter the queue at different times. When A is processed, it adds B and then C, so the queue is [B, C]. Processing B adds D to the **back**, giving [C, D]. A FIFO queue always removes the oldest entry first, so C, which entered earlier, stays ahead of D. Because C is processed before D, C is the first to discover E, so **E's parent is C**. When D is processed later, E is already marked, so D does not change E's parent. That is why the BFS path is A → C → E → F, not A → B → D → E → F.

**2. What does the DFS call for C do when it finds both neighbors marked? Which call resumes on the original map?**
`dfs(C)` records C, then checks its neighbors in order: A is already visited and E is already visited (E called it). It has nothing left to explore, so the loop ends and the call returns. Control goes back to the caller, **`dfs(E)`**, which resumes its loop after C. It skips D (already visited) and then calls `dfs(F)`. That is why F comes after C in the order.

**3. Time and auxiliary space bounds.**
- **BFS:** O(V + E) time. Each vertex enters the queue at most once, and each adjacency row is scanned at most once, which adds up to 2E neighbor checks for an undirected graph. Auxiliary space: `visited` O(V), `parent` O(V), and the queue O(V) in the worst case. Rebuilding the path takes O(V) time, and the returned vector holds at most V vertices: O(V).
- **DFS:** O(V + E) time. Each vertex is entered once, and each row is scanned once. Auxiliary space: `visited` O(V), plus the recursive call stack, which is O(V) in the worst case (a long chain). The returned order vector holds every reachable vertex: O(V).
- **buildGraph** (not a search, for completeness): O(V + E) to add the edges, plus the cost of sorting each row, which is O(E log E) at most. The adjacency list itself uses O(V + E) space.

## AI Use
- **Tool:** Claude.
- **How it helped:** Claude read the assignment page with me and helped me understand what was being asked and led me through difficult moments.
- **How I verified it:** compiled with `-Wall -Wextra -pedantic` (no warnings), checked the demo output against the expected table on Canvas, traced the BFS queue and DFS calls by hand, ran `student_tests` (35 passed, 0 failed), and ran the public validator.
- **One specific design choice:** marking a vertex visited when it enters the queue instead of when it leaves. That stops a vertex from being added twice and makes its first parent permanent.
- **One test that checked it:** Test 8 (F to A). E discovers both C and D. Only the lower ID, C, gets to discover A first, so the path is F, E, C, A.
- **What I learned:** I learned how to make my code work together in the easiest way a lot quicker than the beginning of this class.