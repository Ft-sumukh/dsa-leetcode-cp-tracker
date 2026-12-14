/**
 * Problem: Codeforces 2282E - Semester
 * Contest: Kotlin Heroes: Episode 15
 * URL: https://codeforces.com/contest/2282/problem/E
 * 
 * Status: Attempted / WA on samples 3, 5, 6, 7, 8 (user draft)
 * Note on Bug:
 * - Iterating forward (`for (int i = 0; i < n; i += mid + 1)`) forces attending class 0
 *   and leaves suboptimal gaps at the end (e.g., Sample 3 picks indices 0,4,8 summing to 26 > 19).
 * - Because difficulties are strictly increasing (a[0] < a[1] < ... < a[n-1]), the optimal DP
 *   values dp[i] = a[i] + min_{j in [i-mid-1, i-1]} dp[j] are strictly increasing, so the minimum
 *   valid sum iterates backwards from the rightmost valid last class:
 *     `for (int i = n - 1 - mid; i >= 0; i -= mid + 1) sum += a[i];`
 * 
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        int n;
        long long k;
        cin >> n >> k;

        vector<long long> a(n);

        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }

        int low = 0, high = n;

        while (low < high) {
            int mid = (low + high) / 2;

            long long sum = 0;

            for (int i = 0; i < n; i += mid + 1) {
                sum += a[i];
            }

            if (sum <= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        cout << low << '\n';
    }

    return 0;
}
