#include <bits/stdc++.h>
using namespace std;
#define rep(i, l, r, ...) for (int i = int(l), ##__VA_ARGS__; i <= int(r); ++i)
#define per(i, r, l, ...) for (int i = int(r), ##__VA_ARGS__; i >= int(l); --i)
// #define int ll
typedef long long ll;
#define endl '\n'
int c, T = 1;

namespace LCL {
    constexpr int MAXN = 250 + 10, MAXV = MAXN << 2, P = 998244353;
    inline int chkmn(int &x, int y) { return x = min(x, y); }
    inline int chkmx(int &x, int y) { return x = max(x, y); }
    inline int add(int &x, int y) { return (x += y) >= P ? x -= P : x; }
    inline int tadd(int x, int y) { return add(x, y); }
    inline int mul(int &x, int y) { return (x *= y) %= P; }
    int n, m, a[MAXN], b[MAXN];
    namespace SUB1 {
        map<basic_string<int>, bool> vis;
        int stk[MAXN], tp;
        basic_string<int> sa, sb;
        bool dfs(basic_string<int> now) {
            if (vis[now])
                return 0;
            vis[now] = 1;
            if (now.size() == m && now == sb) {
                cout << "Yes\n";
                rep(i, 1, tp) cout << stk[i] << ' ';
                cout << endl;
                return 1;
            }
            if (now.size() <= m)
                return 0;
            stk[++tp] = 1;
            if (dfs(now.substr(2) + (now[0] ^ now[1])))
                return 1;
            stk[tp] = 2;
            if (dfs((now[now.size() - 1] ^ now[now.size() - 2]) + now.substr(0, now.size() - 2)))
                return 1;
            return tp--, 0;
        }
        void work() {
            vis.clear(), tp = 0, sa.clear(), sb.clear();
            rep(i, 1, n) sa += a[i];
            rep(i, 1, m) sb += b[i];
            if (dfs(sa))
                return;
            cout << "No\n";
        }
    } // namespace SUB1
    void main() {
        cin >> n >> m;
        int xa = 0, xb = 0;
        rep(i, 1, n) cin >> a[i], xa ^= a[i];
        rep(i, 1, m) cin >> b[i], xb ^= b[i];
        if (xa ^ xb)
            return cout << "No\n", void();
        if (m == 1) {
            cout << "Yes\n";
            rep(i, 1, n - m) cout << "1 ";
            cout << endl;
            return;
        }
        if (n <= 16)
            return SUB1::work();
        cout << "No\n";
    }
}

signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> c >> T;
    while (T--)
        LCL::main();
    return 0;
}