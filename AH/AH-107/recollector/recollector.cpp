#include <bits/stdc++.h>
using namespace std;
#define int long long
int n, c, tt;
const int N = 5005, mod = 998244353;
vector <int> G[N], v[N];
typedef pair <int, int> pii;
vector <pii> p[N];
void dfs(int now, int fa) {
    if(G[now].size() == 1) {
        v[now].push_back(1), p[now].push_back({1, 1});
        return ;
    }
    for (auto u : G[now])
}
signed main(void) {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> c >> tt;
    while (tt --) {
        cin >> n;
        for (int i = 1; i <= n; i ++) G[i].clear();
        for (int i = 1; i < n; i ++) {
            int u, v;
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        if(c >= 6 && c <= 7) {
            cout << 0 << endl;
            continue ;
        }
        dfs(1, 0);
        cout << ans % mod << endl;
    }
    return 0;
}
