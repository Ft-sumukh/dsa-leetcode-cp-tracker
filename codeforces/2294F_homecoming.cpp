/**
 * Problem: Codeforces 2294F - Homecoming
 * Contest: Codeforces Round 1139 (Div. 2)
 * URL: https://codeforces.com/problemset/problem/2294/F
 * 
 * Algorithm / Approach:
 * - Any connected monochromatic subgraph S has a unique highest vertex h (in a tree rooted at 1)
 *   and an optimal root u* inside S (choosing R = u* never wastes operations on ancestors of u*).
 * - With u* fixed as the root of S, every vertex x in S \ {u*} must receive total shifts making
 *   it match c[u*], requiring op(x) = (c[parent_S(x)] - c[x] + 26) % 26 operations on x's subtree.
 * - For each edge (u, v) where v is a child of u in the tree rooted at 1:
 *   - Downward cost (u -> v): wd = (cu - cv + 26) % 26
 *   - Upward cost (v -> u): wu = (cv - cu + 26) % 26
 * - Tree Knapsack DP:
 *   - dp[u][0][c]: Max size of a valid connected subgraph inside u's subtree containing u,
 *     with cost <= c and u* NOT inside u's subtree (all edges oriented downward from u).
 *   - dp[u][1][c]: Max size of a valid connected subgraph inside u's subtree containing u,
 *     with cost <= c and u* chosen inside u's subtree.
 * - Transitions when merging child v into u (capped at min(k, 25 * (sz - 1))):
 *   - dp[u][0] + dp[v][0] (cost + wd) -> ndp0
 *   - dp[u][1] + dp[v][0] (cost + wd) -> ndp1 (u* already chosen in u's processed part)
 *   - dp[u][0] + dp[v][1] (cost + wu) -> ndp1 (u* chosen inside v's subtree)
 * - Answer is the maximum value of dp[u][1][c] across all u and 0 <= c <= k.
 * 
 * Time Complexity: O(25 * N * K) using subtree-size cost capping (<= 25 * (sz - 1)).
 * Space Complexity: O(N * K).
 */

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int n, k, ans;
string s;
vector<vector<int>> adj;
vector<array<vector<int>, 2>> dp;
vector<int> sz;

void dfs(int u, int p) {
    dp[u][0][0] = 1;
    dp[u][1][0] = 1;

    for (int v : adj[u]) {
        if (v == p) continue;

        dfs(v, u);

        int cu = s[u - 1] - 'a';
        int cv = s[v - 1] - 'a';

        int wd = (cu - cv + 26) % 26;
        int wu = (cv - cu + 26) % 26;

        vector<int> ndp0 = dp[u][0];
        vector<int> ndp1 = dp[u][1];

        for (int c1 = 0; c1 <= min(k, 25 * (sz[u] - 1)); c1++) {
            if (dp[u][0][c1] < 0 && dp[u][1][c1] < 0)
                continue;

            for (int c2 = 0;
                 c2 <= min(k, 25 * (sz[v] - 1)) && c1 + c2 <= k;
                 c2++) {

                if (c1 + c2 + wd <= k && dp[v][0][c2] > 0) {
                    int nc = c1 + c2 + wd;

                    if (dp[u][0][c1] > 0)
                        ndp0[nc] = max(ndp0[nc],
                            dp[u][0][c1] + dp[v][0][c2]);

                    if (dp[u][1][c1] > 0)
                        ndp1[nc] = max(ndp1[nc],
                            dp[u][1][c1] + dp[v][0][c2]);
                }

                if (c1 + c2 + wu <= k &&
                    dp[u][0][c1] > 0 &&
                    dp[v][1][c2] > 0) {

                    int nc = c1 + c2 + wu;

                    ndp1[nc] = max(ndp1[nc],
                        dp[u][0][c1] + dp[v][1][c2]);
                }
            }
        }

        dp[u][0] = ndp0;
        dp[u][1] = ndp1;

        sz[u] += sz[v];
    }

    for (int c = 0; c <= k; c++)
        ans = max(ans, dp[u][1][c]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        cin >> n >> k >> s;

        adj.assign(n + 1, {});

        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        dp.assign(n + 1, {
            vector<int>(k + 1, -INF),
            vector<int>(k + 1, -INF)
        });

        sz.assign(n + 1, 1);
        ans = 1;

        dfs(1, 0);

        cout << ans << '\n';
    }

    return 0;
}
