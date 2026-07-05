#include <bits/stdc++.h>

#define fst first
#define snd second

const long long IMX = 1ll << 30;
const long long LMX = 1ll << 60;
const long long MOD1 = 998244353;
const long long MOD2 = 1000000007;
const long long MOD3 = 1000000009;

using namespace std;
using ll = long long;
using ld = long double;
const int N = 100005;
int Testid, n, m, rt;
vector <int> G[N];
int f(int x, int y) {
    if (x == rt) {
        if (y == x) return 1;
        return 2;
    }
    else {
        if (y == x) return 1;
        if (y == rt) return 2;
        return 3;
    }
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(nullptr);
    cin >> Testid >> n;
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v), G[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) { if (G[i].size() == n - 1) rt = i; }
    cin >> m;
    while (m--) {
        ll s, t, o1, o2, r, ans = 0; cin >> s >> t >> o1 >> o2 >> r;
        set <int> S1, S2;
        if (!o1) S1.insert(s);
        else {
            if (s != rt and t != rt) S1.insert(s), S1.insert(rt), S1.insert(t);
            else if (s != rt and t == rt) S1.insert(s), S1.insert(t);
            else if (s == rt and t != rt) S1.insert(s), S1.insert(t);
            else S1.insert(rt);
        }
        if (!o2) S2.insert(t);
        else {
            if (s != rt and t != rt) S2.insert(s), S2.insert(rt), S2.insert(t);
            else if (s != rt and t == rt) S2.insert(s), S2.insert(t);
            else if (s == rt and t != rt) S2.insert(s), S2.insert(t);
            else S2.insert(rt);
        }
        for (auto x : S1) { for (auto y : S2) ans += (f(x, y) <= r); }
        cout << ans << '\n';
    }
    return 0;
}
