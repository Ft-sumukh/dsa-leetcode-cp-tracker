/**
 * Problem: Codeforces 2295G - Shortest Statement Ever
 * Contest: Codeforces Round 1140 (Div. 3)
 * URL: https://codeforces.com/contest/2295/problem/G
 * 
 * Algorithm / Approach:
 * - Let g = gcd(x, y, z) and write x = g*a, y = g*b, z = g*c where gcd(a, b, c) = 1.
 * - Then gcd(x + y, y + z, x + z) = g * gcd(a + b, b + c, a + c).
 * - Since gcd(a + b, b + c, a + c) divides 2a, 2b, 2c, it divides 2 * gcd(a, b, c) = 2.
 * - It equals 2 if and only if a, b, c are all odd (i.e. v2(x) = v2(y) = v2(z)), and 1 otherwise.
 * - Splitting the triple sum into two parts:
 *     A(n) = sum_{x,y,z <= n} gcd(x, y, z)
 *          = sum_{d=1}^n phi(d) * floor(n / d)^3
 *     B(n) = sum_{e >= 0} 2^e * sum_{x',y',z' <= floor(n / 2^e), all odd} gcd(x', y', z')
 *          = sum_{d' odd} phi(d') * sum_{e >= 0} 2^e * ceil(floor(n / (d' * 2^e)) / 2)^3
 * - Setting d = d' * 2^e gives a bijection with all positive integers d >= 1, where:
 *     - for odd d (e = 0): coefficient is phi(d)
 *     - for even d (e >= 1): 2^e * phi(d') = 2 * phi(d)
 * - Defining w(d) = phi(d) for odd d and 2 * phi(d) for even d:
 *     S(n) = sum_{d=1}^n phi(d) * floor(n / d)^3 + sum_{d=1}^n w(d) * floor((floor(n / d) + 1) / 2)^3
 * - Precompute phi(1..MAXN) using a linear sieve and prefix sums of phi and w, then answer
 *   each test case in O(sqrt(n)) via floor-division blocking (Harmonic Lemma).
 * 
 * Time Complexity: O(MAXN + sum(sqrt(n))) <= 5e6 + 4.5e5 operations.
 * Space Complexity: O(MAXN) (~46 MB for MAXN = 5e6).
 */

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
static constexpr ll MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    vector<int> queries(t);
    int max_n = 1;
    for (int i = 0; i < t; i++) {
        cin >> queries[i];
        max_n = max(max_n, queries[i]);
    }

    // Linear sieve for Euler's totient function phi(1..max_n)
    vector<int> phi(max_n + 1, 0);
    vector<uint8_t> is_comp(max_n + 1, 0);
    vector<int> primes;
    primes.reserve(max_n / 10 + 16);

    phi[1] = 1;
    for (int i = 2; i <= max_n; i++) {
        if (!is_comp[i]) {
            primes.push_back(i);
            phi[i] = i - 1;
        }
        for (int p : primes) {
            ll nxt = 1LL * i * p;
            if (nxt > max_n) break;
            is_comp[nxt] = 1;
            if (i % p == 0) {
                phi[nxt] = phi[i] * p;
                break;
            } else {
                phi[nxt] = phi[i] * (p - 1);
            }
        }
    }

    // Prefix sums of phi(d) and w(d)
    vector<int> pphi(max_n + 1, 0), pw(max_n + 1, 0);
    for (int i = 1; i <= max_n; i++) {
        pphi[i] = pphi[i - 1] + phi[i];
        if (pphi[i] >= MOD) pphi[i] -= MOD;

        int w = (i & 1) ? phi[i] : (2 * phi[i]);
        if (w >= MOD) w -= MOD;
        pw[i] = pw[i - 1] + w;
        if (pw[i] >= MOD) pw[i] -= MOD;
    }

    // Answer each test case in O(sqrt(n)) via floor-division blocking
    for (int n : queries) {
        ll ans = 0;
        for (int l = 1, r; l <= n; l = r + 1) {
            int q = n / l;
            r = n / q;

            ll c1 = 1LL * q * q % MOD * q % MOD;
            int q2 = (q + 1) / 2;
            ll c2 = 1LL * q2 * q2 % MOD * q2 % MOD;

            ll dphi = pphi[r] - pphi[l - 1];
            if (dphi < 0) dphi += MOD;

            ll dw = pw[r] - pw[l - 1];
            if (dw < 0) dw += MOD;

            ans = (ans + dphi * c1 % MOD + dw * c2 % MOD) % MOD;
        }
        cout << ans << '\n';
    }

    return 0;
}
