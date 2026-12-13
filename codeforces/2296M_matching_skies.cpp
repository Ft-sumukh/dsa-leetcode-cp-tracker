/**
 * Problem: Codeforces 2296M - Matching Skies
 * Contest: 2026-2027 ICPC, NERC, Northern Eurasia Finals
 * URL: https://codeforces.com/contest/2296/problem/M
 * 
 * Algorithm / Approach:
 * - Represent each projector j (1..n) as an indicator column vector v_j in {0, 1}^(n-1)
 *   over the n - 1 stars.
 * - Since there are n vectors in an (n - 1)-dimensional space R^(n-1), they are always
 *   linearly dependent: there exists a non-zero vector x in R^n such that sum_{j=1}^n x_j * v_j = 0.
 * - Partition projectors into:
 *     A = { j : x_j > 0 },   B = { j : x_j < 0 }.
 * - Because every v_j is non-negative and non-zero (each projector projects >= 1 star),
 *   neither A nor B can be empty, A and B are disjoint, and:
 *     sum_{j in A} x_j * v_j = sum_{j in B} (-x_j) * v_j.
 * - Since all coefficients x_j (j in A) and -x_j (j in B) are strictly positive and v_j >= 0,
 *   a coordinate s of the left-hand sum is positive iff at least one projector in A projects star s,
 *   and likewise for B. Hence A and B project the exact same non-empty set of stars.
 * - To avoid floating-point precision loss (0/1 matrices of size 100 can have condition numbers
 *   exceeding 10^20), we use exact fraction-free Bareiss Gauss-Jordan elimination over signed BigInt.
 *   By Hadamard's inequality, intermediate minors stay within ~330 bits, keeping exact integer
 *   divisions fast and completely immune to precision errors.
 * 
 * Time Complexity: O(n^3 * L^2) where L <= 12 limbs (<= 10^6 BigInt ops across sum(n) <= 100).
 * Space Complexity: O(n^2 * L).
 */

#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    static constexpr uint32_t BASE = 1000000000U;
    int sign = 0;
    vector<uint32_t> d;

    BigInt(long long v = 0) {
        if (v == 0) {
            sign = 0;
        } else {
            sign = (v > 0) ? 1 : -1;
            uint64_t uv = (v > 0) ? static_cast<uint64_t>(v)
                                  : static_cast<uint64_t>(-(v + 1)) + 1ULL;
            while (uv > 0) {
                d.push_back(static_cast<uint32_t>(uv % BASE));
                uv /= BASE;
            }
        }
    }

    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
        if (d.empty()) sign = 0;
    }

    static int cmpAbs(const BigInt& a, const BigInt& b) {
        if (a.d.size() != b.d.size())
            return (a.d.size() < b.d.size()) ? -1 : 1;
        for (int i = static_cast<int>(a.d.size()) - 1; i >= 0; --i) {
            if (a.d[i] != b.d[i])
                return (a.d[i] < b.d[i]) ? -1 : 1;
        }
        return 0;
    }

    static BigInt addAbs(const BigInt& a, const BigInt& b) {
        BigInt res;
        size_t n = max(a.d.size(), b.d.size());
        res.d.resize(n);
        uint64_t carry = 0;
        for (size_t i = 0; i < n; ++i) {
            uint64_t cur = carry;
            if (i < a.d.size()) cur += a.d[i];
            if (i < b.d.size()) cur += b.d[i];
            res.d[i] = static_cast<uint32_t>(cur % BASE);
            carry = cur / BASE;
        }
        if (carry > 0) res.d.push_back(static_cast<uint32_t>(carry));
        res.sign = res.d.empty() ? 0 : 1;
        return res;
    }

    // Assumes |a| >= |b|
    static BigInt subAbs(const BigInt& a, const BigInt& b) {
        BigInt res;
        res.d.resize(a.d.size());
        int64_t borrow = 0;
        for (size_t i = 0; i < a.d.size(); ++i) {
            int64_t cur = static_cast<int64_t>(a.d[i]) - borrow -
                          (i < b.d.size() ? static_cast<int64_t>(b.d[i]) : 0LL);
            if (cur < 0) {
                cur += BASE;
                borrow = 1;
            } else {
                borrow = 0;
            }
            res.d[i] = static_cast<uint32_t>(cur);
        }
        res.sign = 1;
        res.trim();
        return res;
    }

    BigInt operator-() const {
        BigInt res = *this;
        res.sign = -res.sign;
        return res;
    }

    BigInt operator+(const BigInt& o) const {
        if (sign == 0) return o;
        if (o.sign == 0) return *this;
        if (sign == o.sign) {
            BigInt res = addAbs(*this, o);
            res.sign = sign;
            return res;
        }
        int c = cmpAbs(*this, o);
        if (c == 0) return BigInt(0);
        if (c > 0) {
            BigInt res = subAbs(*this, o);
            res.sign = sign;
            return res;
        } else {
            BigInt res = subAbs(o, *this);
            res.sign = o.sign;
            return res;
        }
    }

    BigInt operator-(const BigInt& o) const {
        return *this + (-o);
    }

    BigInt mulU32(uint32_t m) const {
        if (sign == 0 || m == 0) return BigInt(0);
        BigInt res;
        res.sign = sign;
        res.d.resize(d.size());
        uint64_t carry = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            uint64_t cur = static_cast<uint64_t>(d[i]) * m + carry;
            res.d[i] = static_cast<uint32_t>(cur % BASE);
            carry = cur / BASE;
        }
        if (carry > 0) res.d.push_back(static_cast<uint32_t>(carry));
        return res;
    }

    BigInt operator*(const BigInt& o) const {
        if (sign == 0 || o.sign == 0) return BigInt(0);
        BigInt res;
        res.sign = sign * o.sign;
        res.d.assign(d.size() + o.d.size(), 0);
        for (size_t i = 0; i < d.size(); ++i) {
            uint64_t carry = 0;
            uint64_t ai = d[i];
            for (size_t j = 0; j < o.d.size(); ++j) {
                uint64_t cur = res.d[i + j] + ai * o.d[j] + carry;
                res.d[i + j] = static_cast<uint32_t>(cur % BASE);
                carry = cur / BASE;
            }
            if (carry > 0) res.d[i + o.d.size()] += static_cast<uint32_t>(carry);
        }
        res.trim();
        return res;
    }

    BigInt operator/(const BigInt& o) const {
        if (sign == 0) return BigInt(0);
        if (cmpAbs(*this, o) < 0) return BigInt(0);
        int res_sign = sign * o.sign;
        BigInt b = o;
        b.sign = 1;
        size_t m = b.d.size();

        BigInt res;
        res.d.assign(d.size(), 0);
        res.sign = res_sign;
        BigInt rem(0);

        for (int i = static_cast<int>(d.size()) - 1; i >= 0; --i) {
            if (!rem.d.empty()) {
                rem.d.insert(rem.d.begin(), d[i]);
            } else if (d[i] != 0) {
                rem.d.push_back(d[i]);
                rem.sign = 1;
            }

            uint32_t q = 0;
            if (cmpAbs(rem, b) >= 0) {
                if (m == 1) {
                    uint64_t top = (rem.d.size() > 1)
                                       ? static_cast<uint64_t>(rem.d[1]) * BASE + rem.d[0]
                                       : rem.d[0];
                    q = static_cast<uint32_t>(min<uint64_t>(BASE - 1, top / b.d[0]));
                } else {
#ifdef __SIZEOF_INT128__
                    __uint128_t d1 = static_cast<__uint128_t>(b.d[m - 1]) * BASE + b.d[m - 2];
                    __uint128_t num = (rem.d.size() == m)
                                          ? (static_cast<__uint128_t>(rem.d[m - 1]) * BASE + rem.d[m - 2])
                                          : (static_cast<__uint128_t>(rem.d[m]) * BASE * BASE +
                                             static_cast<__uint128_t>(rem.d[m - 1]) * BASE + rem.d[m - 2]);
                    __uint128_t est = num / d1;
                    q = static_cast<uint32_t>(min<__uint128_t>(BASE - 1, est));
#else
                    uint32_t lo = 1, hi = BASE - 1;
                    while (lo <= hi) {
                        uint32_t mid = lo + (hi - lo) / 2;
                        if (cmpAbs(b.mulU32(mid), rem) <= 0) {
                            q = mid;
                            lo = mid + 1;
                        } else {
                            hi = mid - 1;
                        }
                    }
#endif
                }
                if (q > 0) {
                    rem = rem - b.mulU32(q);
                    while (rem.sign < 0) {
                        rem = rem + b;
                        --q;
                    }
                    while (cmpAbs(rem, b) >= 0) {
                        rem = rem - b;
                        ++q;
                    }
                }
            }
            res.d[i] = q;
        }
        res.trim();
        return res;
    }
};

void solve() {
    int n;
    cin >> n;

    int R = n - 1, C = n;
    vector<vector<BigInt>> A(R, vector<BigInt>(C, BigInt(0)));

    for (int j = 0; j < n; ++j) {
        int k;
        cin >> k;
        for (int t = 0; t < k; ++t) {
            int star;
            cin >> star;
            A[star - 1][j] = BigInt(1);
        }
    }

    // Bareiss fraction-free Gauss-Jordan elimination up to the first free column
    BigInt prev_piv(1);
    vector<int> piv_cols;
    piv_cols.reserve(R);
    int r = 0;
    int free_col = -1;

    for (int col = 0; col < C; ++col) {
        if (r == R) {
            free_col = col;
            break;
        }
        int sel = -1;
        for (int i = r; i < R; ++i) {
            if (A[i][col].sign != 0) {
                sel = i;
                break;
            }
        }
        if (sel == -1) {
            free_col = col;
            break;
        }
        if (sel != r) swap(A[r], A[sel]);

        BigInt p = A[r][col];
        piv_cols.push_back(col);

        for (int i = 0; i < R; ++i) {
            if (i == r) continue;
            BigInt factor = A[i][col];
            for (int j = 0; j < C; ++j) {
                if (j == col) continue;
                if (A[i][j].sign == 0 && (factor.sign == 0 || A[r][j].sign == 0))
                    continue;
                BigInt num = A[i][j] * p - factor * A[r][j];
                A[i][j] = num / prev_piv;
            }
            A[i][col] = BigInt(0);
        }

        prev_piv = p;
        ++r;
    }

    vector<BigInt> x(C, BigInt(0));
    x[free_col] = prev_piv;
    for (int i = 0; i < static_cast<int>(piv_cols.size()); ++i) {
        x[piv_cols[i]] = -A[i][free_col];
    }

    vector<int> dome1, dome2;
    for (int j = 0; j < C; ++j) {
        if (x[j].sign > 0) dome1.push_back(j + 1);
        else if (x[j].sign < 0) dome2.push_back(j + 1);
    }

    cout << dome1.size();
    for (int idx : dome1) cout << ' ' << idx;
    cout << '\n';

    cout << dome2.size();
    for (int idx : dome2) cout << ' ' << idx;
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
