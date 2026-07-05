#include <bits/stdc++.h>
#define pii pair<int, int>
using namespace std;
const int N = 100100;
int n, m, ic, tot;
vector<int> to[N];
vector<pii> son[N][2];
int len[N][2], id[N][2];
pii nd[N << 1];
void dfs(int u, int fa) {
    len[u][0] = 1;
    for (int v : to[u]) if (v != fa) {
        len[v][1] = 1;
        for (int w : to[u]) if (w != fa && w != v) {
            son[v][1].emplace_back(w, 0), len[v][1] = max(len[v][1], len[w][0] + 1);
        }
        son[v][1].emplace_back(u, 1), len[v][1] = max(len[v][1], len[u][1] + 1);
    }
    for (int v : to[u]) if (v != fa) {
        son[u][0].emplace_back(v, 0), dfs(v, u);
        len[u][0] = max(len[u][0], len[v][0] + 1);
    }
    return;
}
int main() {
    freopen("industry13.in", "r", stdin);
    scanf("%d%d", &ic, &n);
    for (int i = 1, u, v; i < n; ++i) scanf("%d%d", &u, &v), to[u].emplace_back(v), to[v].emplace_back(u);
    dfs(1, 1);
    for (int i = 1; i <= n; ++i) nd[++tot] = pii(i, 0);
    for (int i = 2; i <= n; ++i) nd[++tot] = pii(i, 1);
    sort(nd + 1, nd + tot + 1, [=](pii x, pii y) -> bool{return len[x.first][x.second] < len[y.first][y.second];});
    for (int l = 1, r; l <= tot; l = r + 1) {
        r = l;
        while (r < tot && len[nd[r + 1].first][nd[r + 1].second] == len[nd[r].first][nd[r].second]) ++r;
        
    }
    return 0;
}