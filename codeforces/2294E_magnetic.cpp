/**
 * Problem: Codeforces 2294E - Magnetic
 * Contest: Codeforces Round 1139 (Div. 2)
 * URL: https://codeforces.com/problemset/problem/2294/E
 * 
 * Algorithm / Approach:
 * - Run a 2-state BFS from both starting vertices `a` and `b`:
 *   - `d[v][0]`: Shortest distance from `s` to `v` without waiting at a leaf.
 *   - `d[v][1]`: Shortest walk from `s` to `v` that includes a 1-step wait at some leaf
 *     (degree-1 vertex, `g[u].size() == 1`), which flips distance parity.
 * - Case 1: `da[b][0]` is even (both tokens have matching parity at every vertex `w`):
 *   - Minimize `max(da[w][0], db[w][0])` over all vertices `w` with `g[w].size() != 2`
 *     (leaves and branching vertices where tokens can meet/wait safely).
 * - Case 2: `da[b][0]` is odd (parities differ at every vertex `w`):
 *   - Either meet at a leaf `w` (`g[w].size() == 1`) with `max(da[w][0], db[w][0])`,
 *   - Or meet at a branching vertex `w` (`g[w].size() >= 3`) where one token flips parity
 *     by waiting 1 step at a leaf: `min(max(da[w][1], db[w][0]), max(da[w][0], db[w][1]))`.
 * 
 * Time Complexity: O(N) per testcase (two 2-state BFS passes + linear vertex scan).
 * Space Complexity: O(N) for adjacency list and distance arrays.
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n, a, b;
        scanf("%d %d %d", &n, &a, &b);
        vector<vector<int>> g(n + 1);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            g[u].push_back(v);
            g[v].push_back(u);
        }
        const int INF = 1e9;

        // d[v][0] = plain distance from s
        // d[v][1] = shortest walk from s that waits 1 step at some leaf
        auto bfs = [&](int s) {
            vector<array<int, 2>> d(n + 1, {INF, INF});
            queue<pair<int, int>> q;
            d[s][0] = 0;
            q.push({s, 0});
            while (!q.empty()) {
                auto [u, l] = q.front();
                q.pop();
                if (l == 0 && g[u].size() == 1 && d[u][1] == INF) {
                    d[u][1] = d[u][0] + 1;
                    q.push({u, 1});
                }
                for (int v : g[u]) {
                    if (d[v][l] == INF) {
                        d[v][l] = d[u][l] + 1;
                        q.push({v, l});
                    }
                }
            }
            return d;
        };

        auto da = bfs(a), db = bfs(b);
        int ans = INF;

        if (da[b][0] % 2 == 0) {
            for (int w = 1; w <= n; w++)
                if (g[w].size() != 2)
                    ans = min(ans, max(da[w][0], db[w][0]));
        } else {
            for (int w = 1; w <= n; w++) {
                if (g[w].size() == 1)
                    ans = min(ans, max(da[w][0], db[w][0]));
                else if (g[w].size() >= 3) {
                    ans = min(ans, max(da[w][1], db[w][0]));
                    ans = min(ans, max(da[w][0], db[w][1]));
                }
            }
        }
        printf("%d\n", ans);
    }
}
