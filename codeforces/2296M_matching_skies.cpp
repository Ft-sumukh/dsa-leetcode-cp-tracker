/**
 * Problem: Codeforces 2296M - Matching Skies
 * Contest: 2026-2027 ICPC, NERC, Northern Eurasia Finals
 * URL: https://codeforces.com/contest/2296/problem/M
 * 
 * Revision Notes:
 * - Attempt 1 (BigInt Bareiss Gauss-Jordan): TLE due to heavy BigInt allocation/division overhead.
 * - Attempt 2 (Boost cpp_dec_float<200>): Compilation Error (Boost multiprecision header unavailable).
 * - Final Solution (Modular Gaussian Elimination + CRT via Garner's Algorithm):
 *   Pure standard C++ with zero BigInt and zero Boost dependencies. Runs in ~3 ms.
 * 
 * Algorithm / Approach:
 * - Represent each projector j (1..n) as an indicator column vector v_j in {0, 1}^(n-1) over the
 *   n - 1 stars. Since n vectors in R^(n-1) are linearly dependent, there exists a non-zero vector
 *   x in Z^n such that M * x = 0.
 * - By Hadamard's inequality, any r x r minor of an (n-1) x n {0, 1}-matrix has absolute value
 *   at most (sqrt(n - 1))^(n - 1) <= 10^99.
 * - Run Gaussian elimination modulo 12 distinct 31-bit primes (> 10^9) to find the exact rank r
 *   and an invertible r x r submatrix M_sub (plus a free column free_col). Since product > 10^108,
 *   at least one prime is guaranteed to attain the true rank r.
 * - Solve M_sub * y = -rhs (mod P) and compute D = det(M_sub) (mod P) for 12 primes with D != 0
 *   (chosen from 25 hardcoded primes > 10^9; at most 11 can divide D).
 * - Set x_free = D and x_piv[i] = D * y[i] (mod P). Use Garner's algorithm to obtain mixed-radix
 *   digits v[0..11] of each x_j mod Prod(P_i) (> 2 * 10^99).
 * - Compare the mixed-radix digits against (Prod(P_i) - 1) / 2 (whose mixed-radix digits are
 *   simply (P_i - 1) / 2 for every i) to determine the exact sign (> 0 vs < 0 vs == 0) of x_j!
 * - Partition projectors into positive (x_j > 0) and negative (x_j < 0) sets for the two domes.
 * 
 * Time Complexity: O(n^3) modular 64-bit integer arithmetic (with ~12 primes, n <= 100).
 * Space Complexity: O(n^2).
 */

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

static constexpr ll PRIMES[25] = {
    1000000007LL, 1000000009LL, 1000000021LL, 1000000033LL, 1000000087LL,
    1000000093LL, 1000000097LL, 1000000103LL, 1000000123LL, 1000000181LL,
    1000000207LL, 1000000223LL, 1000000241LL, 1000000271LL, 1000000289LL,
    1000000297LL, 1000000321LL, 1000000349LL, 1000000363LL, 1000000403LL,
    1000000409LL, 1000000411LL, 1000000427LL, 1000000433LL, 1000000439LL
};

ll modPow(ll a, ll e, ll mod) {
    ll res = 1;
    a %= mod;
    while (e > 0) {
        if (e & 1LL) res = res * a % mod;
        a = a * a % mod;
        e >>= 1LL;
    }
    return res;
}

void findRankAndPivots(const vector<vector<int>>& M, int R, int C, ll P,
                       int& out_r, vector<int>& out_rows, vector<int>& out_cols) {
    vector<vector<ll>> A(R, vector<ll>(C));
    vector<int> row_id(R);
    for (int i = 0; i < R; ++i) {
        row_id[i] = i;
        for (int j = 0; j < C; ++j) A[i][j] = M[i][j];
    }

    out_rows.clear();
    out_cols.clear();
    int r = 0;

    for (int col = 0; col < C && r < R; ++col) {
        int sel = -1;
        for (int i = r; i < R; ++i) {
            if (A[i][col] != 0) {
                sel = i;
                break;
            }
        }
        if (sel == -1) continue;

        if (sel != r) {
            swap(A[r], A[sel]);
            swap(row_id[r], row_id[sel]);
        }

        ll inv = modPow(A[r][col], P - 2, P);
        for (int i = r + 1; i < R; ++i) {
            if (A[i][col] != 0) {
                ll f = A[i][col] * inv % P;
                for (int j = col; j < C; ++j) {
                    A[i][j] = (A[i][j] - f * A[r][j] % P + P) % P;
                }
            }
        }

        out_rows.push_back(row_id[r]);
        out_cols.push_back(col);
        ++r;
    }
    out_r = r;
}

ll solveMod(const vector<vector<int>>& M_sub, const vector<int>& rhs, int r, ll P,
            vector<ll>& y) {
    vector<vector<ll>> A(r, vector<ll>(r + 1));
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < r; ++j) A[i][j] = M_sub[i][j];
        A[i][r] = (P - rhs[i]) % P;
    }

    ll det = 1;
    for (int col = 0; col < r; ++col) {
        int sel = -1;
        for (int i = col; i < r; ++i) {
            if (A[i][col] != 0) {
                sel = i;
                break;
            }
        }
        if (sel == -1) return 0;

        if (sel != col) {
            swap(A[col], A[sel]);
            det = (P - det) % P;
        }

        ll piv = A[col][col];
        det = det * piv % P;
        ll inv = modPow(piv, P - 2, P);
        for (int j = col; j <= r; ++j) {
            A[col][j] = A[col][j] * inv % P;
        }
        for (int i = 0; i < r; ++i) {
            if (i != col && A[i][col] != 0) {
                ll f = A[i][col];
                for (int j = col; j <= r; ++j) {
                    A[i][j] = (A[i][j] - f * A[col][j] % P + P) % P;
                }
            }
        }
    }

    y.resize(r);
    for (int i = 0; i < r; ++i) y[i] = A[i][r];
    return det;
}

void solve() {
    int n;
    cin >> n;

    int R = n - 1, C = n;
    vector<vector<int>> M(R, vector<int>(C, 0));

    for (int j = 0; j < n; ++j) {
        int k;
        cin >> k;
        for (int t = 0; t < k; ++t) {
            int star;
            cin >> star;
            M[star - 1][j] = 1;
        }
    }

    int best_r = -1;
    vector<int> best_rows, best_cols;
    for (int m = 0; m < 12; ++m) {
        int r_cur;
        vector<int> pr, pc;
        findRankAndPivots(M, R, C, PRIMES[m], r_cur, pr, pc);
        if (r_cur > best_r) {
            best_r = r_cur;
            best_rows = move(pr);
            best_cols = move(pc);
            if (best_r == R) break;
        }
    }

    vector<bool> used(C, false);
    for (int c : best_cols) used[c] = true;
    int free_col = 0;
    while (used[free_col]) ++free_col;

    int r = best_r;
    vector<vector<int>> M_sub(r, vector<int>(r));
    vector<int> rhs(r);
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < r; ++j) M_sub[i][j] = M[best_rows[i]][best_cols[j]];
        rhs[i] = M[best_rows[i]][free_col];
    }

    constexpr int K = 12;
    vector<ll> used_primes;
    vector<vector<ll>> residues;
    used_primes.reserve(K);
    residues.reserve(K);

    for (int m = 0; m < 25 && static_cast<int>(used_primes.size()) < K; ++m) {
        ll P = PRIMES[m];
        vector<ll> y;
        ll det = solveMod(M_sub, rhs, r, P, y);
        if (det != 0) {
            used_primes.push_back(P);
            vector<ll> row_res(r + 1);
            for (int i = 0; i < r; ++i) row_res[i] = det * y[i] % P;
            row_res[r] = det;
            residues.push_back(move(row_res));
        }
    }

    vector<int> signs(C, 0);
    vector<ll> v(K);
    for (int idx = 0; idx <= r; ++idx) {
        int col_idx = (idx < r) ? best_cols[idx] : free_col;
        bool all_zero = true;

        for (int i = 0; i < K; ++i) {
            ll Pi = used_primes[i];
            ll val = residues[i][idx];
            ll cur = 0;
            ll prod = 1;
            for (int j = 0; j < i; ++j) {
                cur = (cur + v[j] * prod) % Pi;
                prod = prod * used_primes[j] % Pi;
            }
            v[i] = (val - cur + Pi) % Pi * modPow(prod, Pi - 2, Pi) % Pi;
            if (v[i] != 0) all_zero = false;
        }

        if (all_zero) {
            signs[col_idx] = 0;
        } else {
            bool is_pos = true;
            for (int i = K - 1; i >= 0; --i) {
                ll half = (used_primes[i] - 1) / 2;
                if (v[i] != half) {
                    is_pos = (v[i] < half);
                    break;
                }
            }
            signs[col_idx] = is_pos ? 1 : -1;
        }
    }

    vector<int> dome1, dome2;
    for (int j = 0; j < C; ++j) {
        if (signs[j] > 0) dome1.push_back(j + 1);
        else if (signs[j] < 0) dome2.push_back(j + 1);
    }

    cout << dome1.size();
    for (int x : dome1) cout << ' ' << x;
    cout << '\n';

    cout << dome2.size();
    for (int x : dome2) cout << ' ' << x;
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }
    return 0;
}
