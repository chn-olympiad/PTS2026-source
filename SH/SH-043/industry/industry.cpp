#include<bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<int>
const int N = 1e5 + 5;
int n, m, d[N], d0[N], p[N];
vi e[N], h[N];
priority_queue<pair<vi, int>> q;

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> n >> n;
    for (int i = 1; i < n; i++) {
        int u, v; scanf("%lld%lld", &u, &v);
        e[u].emplace_back(v), d0[u]++;
        e[v].emplace_back(u), d0[v]++;
    }
    cin >> m;
    while (m--) {
        int s, t, r; scanf("%lld%lld%lld%lld%lld", &s, &t, &r, &r, &r);
        memcpy(d, d0, sizeof d);
        int rk = n; vi lst, tem;
        for (int i = 1; i <= n; i++)
            if (i != s && d[i] == 1)
                q.push({ {}, i });
        while (!q.empty()) {
            vi V = q.top().first; int u = q.top().second; q.pop();
            if (lst != V) {
                for (int x : tem)
                    p[x] = rk + 1;
                tem.clear(), lst = V;
            }
            tem.emplace_back(u), rk--;
            for (int v : e[u]) {
                d[v]--, h[v].emplace_back(p[u]);
                if (v != s && d[v] == 1)
                    q.push({ h[v], v });
            }
        }
        for (int x : tem)
            p[x] = rk + 1;
        p[s] = 1;
        if (p[t] <= r)
            printf("1\n");
        else printf("0\n");
        for (int i = 1; i <= n; i++)
            h[i].clear();
    }
    return 0;
}
