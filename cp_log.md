# 🏆 Competitive Programming Log

## 📊 Ratings Dashboard

* **Codeforces Rating:** —
* **CodeChef Rating:** —
* **AtCoder Rating:** —

---

## 📉 Weakness Analysis

Identify whether weaknesses in contests are due to:
* **Algorithm Knowledge:** (e.g., didn't know Segment Tree, FFT)
* **Problem-solving:** (e.g., couldn't find the constructive logic/pattern)
* **Speed:** (e.g., solved A and B but ran out of time for C)
* **Mathematics:** (e.g., number theory, combinatorics, probability)
* **Implementation:** (e.g., coding took too long, bugs in implementation)
* **Debugging:** (e.g., spent 45 minutes finding a small bug)
* **Contest Strategy:** (e.g., spent too much time on a hard problem instead of scanning others)
* **Understanding the problem:** (e.g., misread the statement and solved a different problem)

| Weakness Category | Frequency / Notes |
| :--- | :--- |
| Algorithm Knowledge | 1x (1328E: Naive parent climbing gave TLE on deep trees; resolved using Euler tour tin/tout O(1) ancestor check) |
| Problem-solving | |
| Speed | |
| Mathematics | |
| Implementation | 1x (2296M: Custom BigInt Bareiss hit TLE, Boost cpp_dec_float<200> hit CE on judge; resolved via Modular Gaussian Elimination + Garner CRT) |
| Debugging | |
| Contest Strategy | |
| Understanding Problem | |

---

## 📅 Contest Log

| Date | Platform | Contest Name | Rank | Rating (Before ➡️ After) | Attempted | Solved (During/After) | Wrong Subs | Topics | Primary Weakness / Failure Reason |
| :---: | :---: | :--- | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| 2026-11-14 | Codeforces | Codeforces Round 1134 (Div. 4) | — | — | 1 | 1 (H) | 0 | Trees, Binary Search, Tree Diameter | None (Clean solve / Upsolve) |
| 2026-11-14 | Codeforces | Codeforces Round 321 (Div. 2) | — | — | 1 | 1 (C) | 0 | Trees, DFS, Graphs | None (Clean solve / Upsolve) |
| 2026-11-16 | Codeforces | Codeforces Round 629 (Div. 3) | — | — | 1 | 1 (E) | 1 (TLE) | Trees, DFS, Euler Tour, Ancestors | TLE on Test 80: Replaced O(K*H) parent climbing with O(1) tin/tout check |
| 2026-11-17 | Codeforces | Codeforces Round 498 (Div. 3) | — | — | 1 | 1 (E) | 0 | Trees, DFS, Preorder, Euler Tour | None (Clean solve / Upsolve) |
| 2026-11-18 | Codeforces | Codeforces Round 635 (Div. 1) | — | — | 1 | 1 (A) | 0 | Trees, DFS, Greedy, Subtree Size, Sorting | None (Clean solve / Upsolve) |
| 2026-11-19 | Codeforces | Codeforces Round 722 (Div. 1) | — | — | 1 | 1 (A) | 0 | Trees, DP on Trees, Greedy, DFS | None (Clean solve / Upsolve) |
| 2026-12-09 | Codeforces | Codeforces Round 1139 (Div. 2) | — | — | 2 | 2 (E, F) | 0 | Trees, BFS, Parity, Tree Knapsack DP, DFS | None (Clean solve / Upsolve) |
| 2026-12-12 | Codeforces | Codeforces Round 1140 (Div. 3) | — | — | 1 | 1 (G) | 0 | Number Theory, Combinatorics, Euler's Totient, Harmonic Lemma | None (Clean solve / Upsolve) |
| 2026-12-13 | Codeforces | 2026-2027 ICPC, NERC, Northern Eurasia Finals | — | — | 1 | 1 (M) | 2 (TLE, CE) | Linear Algebra, Modular Gaussian Elimination, CRT (Garner) | BigInt Bareiss hit TLE, Boost `cpp_dec_float<200>` hit CE; resolved with 12-prime CRT + Garner |
| 2026-12-14 | Codeforces | Kotlin Heroes: Episode 15 | — | — | 1 | 0 (E attempted) | 1 (WA) | Binary Search, Greedy, DP | Forward step `i = 0; i += mid + 1` fails samples 3,5,6,7,8; needs backward `i = n - 1 - mid` |
| 2026-12-15 | Codeforces | Codeforces Round 1141 (Div. 2) | — | — | 1 | 1 (D2) | 0 | Math, Number Theory, Extended GCD, CRT | None (Clean solve / Upsolve) |

*Platforms: Codeforces / CodeChef / AtCoder*

---

## 📝 Detailed Contest Reviews

*(Use this section to review each contest in detail, analyzing specific problems, wrong submissions, and key takeaways.)*

### Codeforces Round 1134 (Div. 4) (Date: 2026-11-14)
* **Contest URL:** [Codeforces Contest 2290](https://codeforces.com/contest/2290)
* **Solved During/After:** H (2290H - Extra Road)
* **Wrong Submissions:** 0
* **Topics Involved:** Binary Search, Trees, Tree Diameter, Subtree Size
* **Key Problem Review - 2290H (Extra Road):**
  * **Solution File:** [`codeforces/2290H_extra_road.cpp`](file:///d:/leetcode/codeforces/2290H_extra_road.cpp)
  * **Approach:** Binary search on the answer $x$ (the minimum number of unreachable cities after adding at most one shortcut edge). For a candidate $x$, mark all edges whose subtree size exceeds $x$. Any single added shortcut edge can connect the ends of at most one path; hence, all critical edges exceeding $x$ must lie along a single simple path in the tree. We verify this by computing the diameter endpoints among marked nodes using double DFS/BFS and checking if all marked edges are covered by this diameter path.
  * **Complexity:** Time $O(N \log N)$, Space $O(N)$.

### Codeforces Round 321 (Div. 2) (Date: 2026-11-14)
* **Contest URL:** [Codeforces Contest 580](https://codeforces.com/contest/580)
* **Solved During/After:** C (580C - Kefa and Park)
* **Wrong Submissions:** 0
* **Topics Involved:** Trees, Depth-First Search (DFS), Graphs
* **Key Problem Review - 580C (Kefa and Park):**
  * **Solution File:** [`codeforces/580C_kefa_and_park.cpp`](file:///d:/leetcode/codeforces/580C_kefa_and_park.cpp)
  * **Approach:** Perform DFS from the root (vertex 1) down to the leaves, keeping track of the running consecutive count of vertices with cats along the current root-to-node path. If the current vertex has a cat, increment the consecutive count; otherwise, reset it to 0. If `consecutive > m`, prune that subtree immediately. If a leaf vertex is reached without exceeding $m$ consecutive cats, increment the valid restaurant count.
  * **Complexity:** Time $O(N)$, Space $O(N)$.

### Codeforces Round 629 (Div. 3) (Date: 2026-11-16)
* **Contest URL:** [Codeforces Contest 1328](https://codeforces.com/contest/1328)
* **Solved During/After:** E (1328E - Tree Queries)
* **Wrong Submissions:** 1 (TLE on Test 80)
* **Main Reason for Failure / Refactoring:** Initial solution climbed parent pointers step-by-step (`while (depth[v] > depth[p]) v = parent[v]`), which degraded to $O(K \cdot H)$ per query ($O(K \cdot N)$ on degenerate chain trees) causing TLE on test 80. Refactored to precompute Euler tour entry/exit timestamps (`tin`, `tout`) via iterative DFS, enabling $O(1)$ ancestor verification (`tin[u] <= tin[v] && tout[v] <= tout[u]`).
* **Topics Involved:** Trees, Depth-First Search (DFS), Euler Tour Timestamps (`tin`/`tout`), Ancestor Checking
* **Key Problem Review - 1328E (Tree Queries):**
  * **Solution File:** [`codeforces/1328E_tree_queries.cpp`](file:///d:/leetcode/codeforces/1328E_tree_queries.cpp)
  * **Approach:** A query vertex $u$ is within distance 1 of a root-to-$v$ path if and only if $u$ or $parent[u]$ lies on the path. Since the path begins at the root, every node on it is an ancestor of the path endpoint. Therefore, replacing each $u$ (except 1) with $parent[u]$ reduces the problem to checking if all adjusted vertices lie on a single ancestor chain. We pick the deepest vertex among the query set as the target endpoint, and verify that the parent of every other query vertex is an ancestor of this deepest vertex using $O(1)$ Euler tour entry/exit timestamp intervals.
  * **Complexity:** Time $O(N + \sum K)$, Space $O(N)$.

### Codeforces Round 498 (Div. 3) (Date: 2026-11-17)
* **Contest URL:** [Codeforces Contest 1006](https://codeforces.com/contest/1006)
* **Solved During/After:** E (1006E - Military Problem)
* **Wrong Submissions:** 0
* **Topics Involved:** Trees, Depth-First Search (DFS), Preorder Traversal, Subtree Range
* **Key Problem Review - 1006E (Military Problem):**
  * **Solution File:** [`codeforces/1006E_military_problem.cpp`](file:///d:/leetcode/codeforces/1006E_military_problem.cpp)
  * **Approach:** Subordinates are visited in increasing order of IDs, exactly matching a DFS preorder traversal where child adjacency lists are sorted. Using an iterative DFS, record preorder sequence `order` and subtree bounds `tin[u]` and `tout[u]`. The entire subtree of `u` occupies contiguous positions `order[tin[u] ... tout[u]]`. For each query `(u, k)`, the $k$-th visited subordinate is located at index `pos = tin[u] + k - 1`. If `pos <= tout[u]`, answer is `order[pos]`; otherwise `-1`.
  * **Complexity:** Time $O(N + Q)$ ($O(N)$ DFS preprocessing, $O(1)$ per query), Space $O(N)$.

### Codeforces Round 635 (Div. 1) (Date: 2026-11-18)
* **Contest URL:** [Codeforces Contest 1336](https://codeforces.com/contest/1336) *(also Div. 2 Problem C / 1337C)*
* **Solved During/After:** A (1336A - Linova and Kingdom)
* **Wrong Submissions:** 0
* **Topics Involved:** Trees, Depth-First Search (DFS), Greedy, Subtree Sizes, Sorting
* **Key Problem Review - 1336A (Linova and Kingdom):**
  * **Solution File:** [`codeforces/1336A_linova_and_kingdom.cpp`](file:///d:/leetcode/codeforces/1336A_linova_and_kingdom.cpp)
  * **Approach:** Root the tree at capital city 1 with 1-indexed depth (`depth[1] = 1`). Run an iterative DFS to record traversal order, parents, and depths, then accumulate subtree sizes `sz[u]` bottom-up in reverse DFS order. Making node `u` an industrial city contributes `(depth[u] - 1)` happiness from its ancestors minus `(sz[u] - 1)` lost by its descendants, giving a net greedy score of `depth[u] - sz[u]`. Because every child strictly scores higher than its parent, sorting scores descending and summing the top `k` automatically selects valid subtrees first and yields the maximum happiness.
  * **Complexity:** Time $O(N \log N)$ (sorting scores; DFS and subtree calculation are $O(N)$), Space $O(N)$.

### Codeforces Round 722 (Div. 1) (Date: 2026-11-19)
* **Contest URL:** [Codeforces Contest 1528](https://codeforces.com/contest/1528) *(also Div. 2 Problem C / 1529C)*
* **Solved During/After:** A (1528A - Parsa's Humongous Tree)
* **Wrong Submissions:** 0
* **Topics Involved:** Trees, Dynamic Programming (Tree DP), Greedy, DFS
* **Key Problem Review - 1528A (Parsa's Humongous Tree):**
  * **Solution File:** [`codeforces/1528A_parsas_humongous_tree.cpp`](file:///d:/leetcode/codeforces/1528A_parsas_humongous_tree.cpp)
  * **Approach:** Because the objective is a sum of convex functions $|a_u - a_v|$, the optimal value for each vertex $u$ is guaranteed to lie at an extreme boundary: either $a_u = l_u$ or $a_u = r_u$. We run an iterative DFS to build parent pointers and topological order, then compute a 2-state Tree DP bottom-up in reverse DFS order: $dp[u][0]$ (if choosing $l_u$) and $dp[u][1]$ (if choosing $r_u$). For each child $v$, transition greedily by taking the maximum between $v$ picking $l_v$ and $r_v$. Total answer is $\max(dp[1][0], dp[1][1])$.
  * **Complexity:** Time $O(N)$ per testcase ($O(\sum N)$ overall), Space $O(N)$.

### Codeforces Round 1139 (Div. 2) (Date: 2026-12-09 / 2026-12-11)
* **Contest URL:** [Codeforces Contest 2294](https://codeforces.com/contest/2294)
* **Solved During/After:** E (2294E - Magnetic), F (2294F - Homecoming)
* **Wrong Submissions:** 0
* **Topics Involved:** Trees, BFS, Parity, Tree Knapsack DP, DFS
* **Key Problem Review - 2294E (Magnetic):**
  * **Solution File:** [`codeforces/2294E_magnetic.cpp`](file:///d:/leetcode/codeforces/2294E_magnetic.cpp)
  * **Approach:** Run a 2-state BFS from both `a` and `b` computing `d[v][0]` (plain shortest distance) and `d[v][1]` (shortest walk that waits 1 step at any leaf to flip distance parity). If `da[b][0]` is even, minimize `max(da[w][0], db[w][0])` over all non-degree-2 vertices `w`. If odd, tokens can either meet at a leaf (`max(da[w][0], db[w][0])`) or at a vertex of degree $\ge 3$ where one token flips parity at a leaf (`min(max(da[w][1], db[w][0]), max(da[w][0], db[w][1]))`).
  * **Complexity:** Time $O(N)$, Space $O(N)$.
* **Key Problem Review - 2294F (Homecoming):**
  * **Solution File:** [`codeforces/2294F_homecoming.cpp`](file:///d:/leetcode/codeforces/2294F_homecoming.cpp)
  * **Approach:** Any connected monochromatic subgraph $S$ has a unique highest vertex $h$ in the tree rooted at 1 and an optimal root $u^* \in S$ (choosing $R = u^*$ avoids wasting operations on ancestors of $u^*$). For every edge $(u, v)$ where $v$ is a child of $u$, orienting away from $u$ costs $w_d = (c_u - c_v + 26) \bmod 26$, while orienting upward towards $u$ costs $w_u = (c_v - c_u + 26) \bmod 26$. Maintain a 2-state Tree Knapsack DP: `dp[u][0][c]` (max size containing $u$ with cost $c$, $u^* \notin T_u$) and `dp[u][1][c]` (max size containing $u$ with cost $c$, $u^* \in T_u$), capping inner loops by $\min(k, 25 \cdot (\text{sz} - 1))$. The answer is $\max_{u, c \le k} dp[u][1][c]$.
  * **Complexity:** Time $O(25 \cdot N \cdot K)$, Space $O(N \cdot K)$.

### Codeforces Round 1140 (Div. 3) (Date: 2026-12-12)
* **Contest URL:** [Codeforces Contest 2295](https://codeforces.com/contest/2295)
* **Solved During/After:** G (2295G - Shortest Statement Ever)
* **Wrong Submissions:** 0
* **Topics Involved:** Number Theory, Combinatorics, Euler's Totient Function, Möbius Inversion / Floor-Division Blocking
* **Key Problem Review - 2295G (Shortest Statement Ever):**
  * **Solution File:** [`codeforces/2295G_shortest_statement_ever.cpp`](file:///d:/leetcode/codeforces/2295G_shortest_statement_ever.cpp)
  * **Approach:** Using $\gcd(x+y, y+z, x+z) = \gcd(x, y, z) \cdot (1 + \mathbf{1}[v_2(x) = v_2(y) = v_2(z)])$ and $\gcd(x, y, z) = \sum_{d \mid \gcd(x, y, z)} \varphi(d)$, the sum simplifies to $\sum_{d=1}^n \varphi(d) \lfloor n/d \rfloor^3 + \sum_{d=1}^n w(d) \lfloor (\lfloor n/d \rfloor + 1)/2 \rfloor^3$, where $w(d) = \varphi(d)$ for odd $d$ and $2\varphi(d)$ for even $d$. Precompute $\varphi$ via linear sieve and prefix sums up to $\max n$, then evaluate each query in $O(\sqrt{n})$ using floor-division blocking.
  * **Complexity:** Time $O(\max n + \sum \sqrt{n})$, Space $O(\max n)$.

### 2026-2027 ICPC, NERC, Northern Eurasia Finals (Date: 2026-12-13 / Updated 2026-12-15)
* **Contest URL:** [Codeforces Contest 2296](https://codeforces.com/contest/2296)
* **Solved During/After:** M (2296M - Matching Skies)
* **Wrong Submissions:** 2 (TLE on `BigInt` Bareiss; CE on `boost/multiprecision/cpp_dec_float.hpp`)
* **Main Reason for Failure / Refactoring:** Custom `BigInt` Bareiss hit TLE, and Boost `cpp_dec_float<200>` failed to compile on the judge. Replaced with pure standard C++ **Modular Gaussian Elimination + Chinese Remainder Theorem (Garner's algorithm)** using 12 distinct 31-bit primes ($> 10^{108} \gg 2 \cdot 10^{99}$ Hadamard bound) and mixed-radix sign comparison against $(P_i - 1)/2$.
* **Topics Involved:** Linear Algebra, Modular Gaussian Elimination, Chinese Remainder Theorem (Garner's Algorithm)
* **Key Problem Review - 2296M (Matching Skies):**
  * **Solution File:** [`codeforces/2296M_matching_skies.cpp`](file:///d:/leetcode/codeforces/2296M_matching_skies.cpp)
  * **Approach:** Treat each projector $j \in \{1..n\}$ as a column vector $v_j \in \{0, 1\}^{n-1}$ over the $n-1$ stars. Because $n$ vectors in $\mathbb{R}^{n-1}$ are linearly dependent, there exists $x \in \mathbb{Z}^n \setminus \{0\}$ with $Mx = 0$ and $|x_j| \le 10^{99}$. Find exact rank $r$ and an invertible $r \times r$ submatrix via modular elimination, solve $M_{\text{sub}} y \equiv -\text{rhs} \pmod P$ across 12 non-singular 31-bit primes to obtain $x_j \equiv \det(M_{\text{sub}}) \cdot y_j \pmod P$, recover mixed-radix Garner digits, and compare against $(P_i - 1)/2$ to partition into positive and negative dome sets.
  * **Complexity:** Time $O(n^3)$ 64-bit modular arithmetic, Space $O(n^2)$.

### Kotlin Heroes: Episode 15 (Date: 2026-12-14)
* **Contest URL:** [Codeforces Contest 2282](https://codeforces.com/contest/2282)
* **Attempted:** E (2282E - Semester)
* **Wrong Submissions:** 1 (WA on samples 3, 5, 6, 7, 8)
* **Topics Involved:** Binary Search, Greedy, Dynamic Programming
* **Key Problem Review - 2282E (Semester):**
  * **Solution Files:** [`codeforces/2282E_semester.cpp`](file:///d:/leetcode/codeforces/2282E_semester.cpp), [`codeforces/2282E_semester.kt`](file:///d:/leetcode/codeforces/2282E_semester.kt)
  * **Bug / Fix Analysis:** Pushed user's initial forward-stepping binary search (`i = 0; i < n; i += mid + 1`), which fails samples 3, 5, 6, 7, and 8 because attending index `0` is suboptimal when skipping up to `mid` classes at the start saves heavier elements near the end. Since $a$ is strictly increasing, $dp[i]$ is strictly increasing, so optimal selection steps backwards from `n - 1 - mid` (`for (int i = n - 1 - mid; i >= 0; i -= mid + 1)`).
  * **Complexity:** Time $O(N \log N)$, Space $O(N)$.

### Codeforces Round 1141 (Div. 2) (Date: 2026-12-15)
* **Contest URL:** [Codeforces Contest 2297](https://codeforces.com/contest/2297)
* **Solved During/After:** D2 (2297D2 - Add and Protect (hard version))
* **Wrong Submissions:** 0
* **Topics Involved:** Math, Number Theory, Extended Euclidean Algorithm, Modular Arithmetic
* **Key Problem Review - 2297D2 (Add and Protect (hard version)):**
  * **Solution File:** [`codeforces/2297D2_add_and_protect.cpp`](file:///d:/leetcode/codeforces/2297D2_add_and_protect.cpp)
  * **Approach:** Letting $S = \sum c_i$, the target values satisfy $c_i \equiv a_i - b_i + S \pmod m$. Summing over all $n$ elements gives $(n - 1)S \equiv B - A \pmod m$, so a valid operation sequence exists iff $B \equiv A \pmod{g}$ where $g = \gcd(n - 1, m)$. Maximize $B = n(m - 1) - ((n(m - 1) - A) \bmod g)$, set $b_0 = m - 1 - \text{rem}$ and $b_i = m - 1$ for $i \ge 1$, solve for $S \bmod m$ via Extended GCD, and restore $c_i = (a_i - b_i + s_0) \bmod m$.
  * **Complexity:** Time $O(n + \log m)$ per test case, Space $O(n)$.

