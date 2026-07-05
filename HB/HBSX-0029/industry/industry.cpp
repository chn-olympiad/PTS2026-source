#include <bits/stdc++.h>
using namespace std;
// #define int ll
typedef long long ll;
#define rep(i, l, r, ...) for (int i = int(l), ##__VA_ARGS__; i <= int(r); ++i)
#define per(i, r, l, ...) for (int i = int(r), ##__VA_ARGS__; i >= int(l); --i)
#define ep emplace
#define eb emplace_back
#define SZ(x) int((x).size())
#define fi first
#define se second
#define endl '\n'
typedef vector<int> vi;
int c, T = 1;
namespace LCL {
    constexpr int MAXN = 1e5 + 10, P = 998244353;
    inline int add(int &x, int y) { return (x += y) >= P ? x -= P : x; }
    inline int mul(int &x, int y) { return (x *= y) %= P; }
    inline int chkmn(int &x, int y) { return x = min(x, y); }
    inline int chkmx(int &x, int y) { return x = max(x, y); }
    inline int tadd(int x, int y) { return add(x, y); }
    int n, m;
    vi e[MAXN];
    void main() {
        cin >> n;
        rep(i, 2, n, u, v) cin >> u >> v, e[u].eb(v), e[v].eb(u);

    }
} // namespace LCL
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> c;
    while (T--)
        LCL::main();
    return 0;
}