#include <bits/stdc++.h>
// #define int long long
using namespace std;
typedef long long ll;
int cas, n, m;
vector<int> G[100005];
void solve1() {
    cin >> n;
    for (int i=1;i<n;i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    int o;
    if (G[1].size() == 1) o = G[1][0];
    else o = 1;
    cin >> m;
    while (m--) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        vector<int> v1, v2;
        if (ox) {
            if (s != o && t != o) v1 = {s, o, t};
            else if (s == t) v1 = {s};
            else v1 = {s, t};
        } else v1 = {s};
        if (oy) {
            if (s != o && t != o) v2 = {s, o, t};
            else if (s == t) v2 = {s};
            else v2 = {s, t};
        } else v2 = {t};
        int cnt = 0;
        for (int x : v1)
            for (int y : v2)
                if (x == o)
                    if (y == o) cnt += 1 <= r;
                    else cnt += 2 <= r;
                else if (y == o) cnt += 2 <= r;
                else if (y == x) cnt += 1 <= r;
                else cnt += 3 <= r;
        cout << cnt << "\n";
    }
}
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin >> cas;
    solve1();
    return 0;
}