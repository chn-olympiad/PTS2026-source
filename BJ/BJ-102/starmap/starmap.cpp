# include <bits/stdc++.h>
# include "starmap.h"
using namespace std;

void init(int c, int t) {

}
const int MAXN = 1e3 + 10;
int g[MAXN][MAXN], n, m, k, p, d[MAXN];
vector <vector <int> > ans;
set <int> st[MAXN];
priority_queue <pair <int, int> > q;
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    ::n = n, ::m = m, ::k = k, ::p = p;
    ans.clear();
    for (int i = 1;i <= n; i++) st[i].clear();
    memset(g, 0, sizeof g);
    memset(d, 0, sizeof d);
    while (!q.empty()) q.pop();
    for (int i = 0; i < m; i++) {
        g[u[i]][v[i]] = 1;
        g[v[i]][u[i]] = 1;
    }
    for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) {
        g[i][j] ^= 1;
        g[j][i] ^= 1;
        if (g[i][j]) {
            d[i]++, d[j]++;
            st[i].insert(j);
            st[j].insert(i);
        }
    }
    for (int i = 1; i <= n; i++) {
        assert(d[i] == st[i].size());
        
        q.push({d[i], i});
    }
    while (1) {
        auto [mx, u] = q.top(); q.pop() ;
        if (mx != d[u]) continue;
        if (mx <= 1) break;
        int x = *st[u].begin();
        int y = *(--st[u].end());
        // assert(u != x && x != y && u != y);
        // assert(u >= 1 && u <= n && x >= 1 && x <= n && y >= 1 && y <= n);
        // cerr << u << " " << x<< " " << y << endl ;
        // return ;
        ans.push_back(vector <int> {u, x, y});
        st[u].erase(x);
        st[u].erase(y);
        st[x].erase(u);
        st[y].erase(u);
        g[u][x] = g[x][u] = 0;
        g[u][y] = g[y][u] = 0;
        d[u] -= 2, d[x]--, d[y]--;

        assert(d[u] == st[u].size());
        assert(d[x] == st[x].size());
        assert(d[y] == st[y].size());
        if (g[x][y]) {
            st[x].erase(y);
            st[y].erase(x);
            g[x][y] = g[y][x] = 0;
            d[x]--, d[y]--;
        } else {
            st[x].insert(y);
            st[y].insert(x);
            g[x][y] = g[y][x] = 1;
            d[x]++, d[y]++;
        }
        assert(d[u] == st[u].size());
        assert(d[x] == st[x].size());
        assert(d[y] == st[y].size());
        q.push({d[u], u});
        q.push({d[x], x});
        q.push({d[y], y});
    }
    int cnt = 0;
    for (int i = 1;i <= n; i++) for (int j = i + 1; j <= n; j++) cnt += g[i][j];
    report(n * (n - 1) / 2 - cnt);
    for (int i = 0; i < ans.size(); i++) {
        invert(ans[i]);
    }
}