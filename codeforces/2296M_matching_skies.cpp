/**
 * Problem: Codeforces 2296M - Matching Skies
 * Contest: 2026-2027 ICPC, NERC, Northern Eurasia Finals
 * URL: https://codeforces.com/contest/2296/problem/M
 * 
 * Optimization Note (Fix for TLE in Previous Submission):
 * - The previous custom `BigInt` Bareiss Gauss-Jordan elimination eliminated both above and below
 *   every pivot across all columns, incurring heavy `BigInt` division overhead and hitting TLE.
 * - Replaced with standard Gaussian elimination with partial pivoting and back-substitution using
 *   200-digit high-precision floating-point (`boost::multiprecision::cpp_dec_float<200>`), which
 *   exceeds the ~100-digit Hadamard determinant bound while eliminating only below pivots (`i > r`)
 *   and skipping `BigInt` division overhead.
 * 
 * Algorithm / Approach:
 * - Represent each projector i (0..n-1) as an indicator column vector v_i in {0, 1}^(n-1) over the
 *   n - 1 stars. Since n vectors in R^(n-1) are linearly dependent, there exists a non-zero vector
 *   ans in R^n such that sum(ans[i] * v_i) = 0.
 * - Perform Gaussian elimination with partial pivoting using `cpp_dec_float<200>` to obtain row
 *   echelon form, pick a free column (`ans[freeCol] = 1`), and solve for pivot variables via
 *   back-substitution.
 * - Partition projectors into positive (`ans[i] > 0`) and negative (`ans[i] < 0`) sets; since every
 *   v_i is non-negative and non-zero, both sets are non-empty, disjoint, and cover the exact same
 *   non-empty set of stars.
 * 
 * Time Complexity: O(n^3) high-precision float operations (n <= 100).
 * Space Complexity: O(n^2).
 */

#include <bits/stdc++.h>
#include <boost/multiprecision/cpp_dec_float.hpp>
using namespace std;

using ld = boost::multiprecision::number<
    boost::multiprecision::cpp_dec_float<200>
>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<vector<ld>> a(n - 1, vector<ld>(n, 0));

        for (int i = 0; i < n; i++) {
            int k;
            cin >> k;

            while (k--) {
                int x;
                cin >> x;
                a[x - 1][i] = 1;
            }
        }

        vector<int> pivot;
        int r = 0;

        for (int c = 0; c < n && r < n - 1; c++) {
            int p = r;

            for (int i = r + 1; i < n - 1; i++) {
                if (abs(a[i][c]) > abs(a[p][c])) {
                    p = i;
                }
            }

            if (a[p][c] == 0)
                continue;

            swap(a[p], a[r]);

            ld val = a[r][c];

            for (int j = c; j < n; j++) {
                a[r][j] /= val;
            }

            for (int i = r + 1; i < n - 1; i++) {
                ld factor = a[i][c];

                for (int j = c; j < n; j++) {
                    a[i][j] -= factor * a[r][j];
                }
            }

            pivot.push_back(c);
            r++;
        }

        vector<bool> used(n, false);

        for (int c : pivot)
            used[c] = true;

        int freeCol = 0;

        while (used[freeCol])
            freeCol++;

        vector<ld> ans(n, 0);
        ans[freeCol] = 1;

        for (int i = r - 1; i >= 0; i--) {
            int c = pivot[i];

            ld sum = 0;

            for (int j = c + 1; j < n; j++) {
                sum += a[i][j] * ans[j];
            }

            ans[c] = -sum;
        }

        vector<int> first, second;

        for (int i = 0; i < n; i++) {
            if (ans[i] > 0)
                first.push_back(i + 1);
            else if (ans[i] < 0)
                second.push_back(i + 1);
        }

        cout << first.size();
        for (int x : first)
            cout << " " << x;
        cout << '\n';

        cout << second.size();
        for (int x : second)
            cout << " " << x;
        cout << '\n';
    }

    return 0;
}
