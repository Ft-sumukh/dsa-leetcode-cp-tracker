/**
 * Problem: Codeforces 2297D2 - Add and Protect (hard version)
 * Contest: Codeforces Round 1141 (Div. 2)
 * URL: https://codeforces.com/contest/2297/problem/D2
 * 
 * Algorithm / Approach:
 * - Let c_i in [0, m - 1] be the number of times index i is chosen, and S = sum(c_i).
 * - Each element a_i is incremented (S - c_i) times modulo m, giving final value:
 *     b_i = (a_i + S - c_i) mod m  <=>  c_i = (a_i - b_i + S) mod m.
 * - Summing over i = 1..n yields:
 *     (n - 1) * S == B - A (mod m), where A = sum(a_i) and B = sum(b_i).
 * - Letting g = gcd(n - 1, m), a valid sequence of operations achieving array b exists
 *   if and only if B == A (mod g).
 * - To maximize B <= n * (m - 1), take rem = (n * (m - 1) - A) mod g and bestSum = n * (m - 1) - rem.
 * - Since 0 <= rem < g <= m, we can set target b_0 = (m - 1) - rem and b_i = m - 1 for i >= 1.
 * - Solve (n - 1) * s0 == (bestSum - A) (mod m) via Extended Euclidean Algorithm, then recover
 *   c_i = (a_i - b_i + s0) mod m.
 * 
 * Time Complexity: O(n + log m) per test case.
 * Space Complexity: O(n).
 */

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll exgcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll g = exgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

void solve() {
    int n;
    ll m;
    cin >> n >> m;

    vector<ll> a(n);
    ll initialSum = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        initialSum += a[i];
    }

    ll maxPossible = 1LL * n * (m - 1);
    ll x, y;
    ll g = exgcd(n - 1, m, x, y);

    ll rem = (maxPossible - initialSum) % g;
    if (rem < 0) rem += g;
    ll bestSum = maxPossible - rem;

    ll diff = (bestSum - initialSum) % m;
    if (diff < 0) diff += m;

    ll modPrime = m / g;
    ll xNorm = (x % modPrime + modPrime) % modPrime;
    ll s0 = (xNorm * ((diff / g) % modPrime)) % modPrime;

    cout << bestSum << '\n';
    for (int i = 0; i < n; ++i) {
        ll target = (i == 0) ? (m - 1 - rem) : (m - 1);
        ll ops = ((a[i] - target + s0) % m + m) % m;
        cout << ops << (i + 1 == n ? '\n' : ' ');
    }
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
