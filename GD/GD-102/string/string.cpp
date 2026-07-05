#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using ui = unsigned int;
using ull = unsigned long long;
using pii = pair<int, int>;
const int K = 3e3 + 5;
const int inf = 1e9;

template<typename T> void chk_min(T &x, const T &y) { x = x < y ? x : y; }
template<typename T> void chk_max(T &x, const T &y) { x = x < y ? y : x; }
template<typename T> T lowbit(T x) { return x & -x; }

int tid, tc, n, k;
string s;

namespace BF1 {
    string solve() {
        auto cnt = [&](const string &str) {
            int res = 0, len = str.size();
            for (int i = 0; i < len; ++i)
                for (int j = i; j < len; ++j) {
                    res += str.substr(i, j - i + 1) < s;
                    if (res == k + 1) return res;
                }
            return res;
        };
        for (int len = n; len <= 15; ++len) {
            for (int s = 0; s < 1 << len; ++s) {
                string str;
                for (int i = 0; i < len; ++i) str += '0' + (s >> i & 1);
                bool ok = 0;
                for (int i = 0; i <= len - n; ++i) ok |= str.substr(i, n) == ::s;
                if (ok && cnt(str) == k) return str;
            }
        }
        return "Impossible";
    }
}

namespace BF2 {
    int f[K], g[K];
    ll calc(int x) { return (ll)x * (x + 1) >> 1; }
    void init() {
        fill(f + 1, f + k + 1, inf);
        f[0] = 0;
        for (int i = 2; i < n; ++i) {
            ll v = calc(i - 1);
            for (int j = v; j <= k; ++j)
                if (f[j - v] + i < f[j])
                    f[j] = f[j - v] + i, g[j] = i;
        }
    }
    string solve() {
        init();
        int v = calc(n - 1) + n - 1;
        if (v > k) return "Impossible";
        pii mn = {inf, 0};
        for (int t = 0;; ++t) {
            int d = k - v - t * (n - 1);
            if (d < 0) break;
            chk_min(mn, {n + t + f[d], t});
        }
        string res = s;
        int t = mn.second;
        for (int i = 0; i < t; ++i) res += '0';
        k -= v + t * (n - 1);
        while (k) {
            res += '1';
            for (int i = 0; i < g[k] - 1; ++i) res += '0';
            k -= calc(g[k] - 1);
        }
        return res;
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("string.in", "r", stdin), freopen("string.out", "w", stdout);
    cin >> tid >> tc;
    while (tc--) {
        cin >> n >> k >> s;
        if (tid <= 3) cout << BF1::solve() << '\n';
        else if (tid <= 6) cout << BF2::solve() << '\n';
        else cout << BF1::solve() << '\n';
    }
    return 0;
}