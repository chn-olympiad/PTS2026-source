#include <bits/stdc++.h>
#define int long long
#define For(i, a, b) for (int i = (a); i <= (b); i ++)
#define foR(i, a, b) for (int i = (a); i >= (b); i --)
using namespace std;
int c, n;
vector <int> G[100005];
int d[100005], dep[100005], fa[100005][17];
int rk[2005][2005];
bool gg[2005];
void dfs (int u) {
    For (i, 1, 16) fa[u][i] = fa[fa[u][i - 1] ][i - 1];
    for (int v : G[u]) {
        if (v == fa[u][0]) continue;
        fa[v][0] = u;
        dep[v] = dep[u] + 1;
        dfs (v);
    }
}
int lca (int x, int y) {
    if (dep[x] < dep[y]) swap (x, y);
    foR (i, 16, 0) if (dep[fa[x][i] ] >= dep[y]) x = fa[x][i];
    if (x == y) return x;
    foR (i, 16, 0) if (fa[x][i] != fa[y][i]) {
        x = fa[x][i];
        y = fa[y][i];
    }
    return fa[x][0];
}
int ffa[100005];
vector <int> vv[100005];
void dffs (int u) {
	int cnt = 0;
	for (int v : G[u]) {
		if (v == ffa[u]) continue;
		dep[v] = dep[u] + 1;
		ffa[v] = u;
		dffs (v);
		for (int i : vv[v]) vv[u].push_back (i);
		++ cnt;
	}
	if (cnt == 0) vv[u].push_back (dep[u]);
}
bool cmp (int i, int j) {
	int v = min (vv[i].size (), vv[j].size () );
	For (k, 0, v - 1) {
		if (vv[i][k] > vv[j][k]) return 1;
		else if (vv[i][k] < vv[j][k]) return 0;
	}
	if (vv[i].size () > vv[j].size () ) return 1;
	return 0;
}
signed main () {
	freopen ("industry.in", "r", stdin);
	freopen ("industry.out", "w", stdout);
	cin >> c >> n;
	For (i, 2, n) {
        int u, v;
        cin >> u >> v;
        ++ d[u];
        ++ d[v];
        G[u].push_back (v);
        G[v].push_back (u);
    }
    if (c == 2) {
		dep[1] = 1;
		dfs (1);
	}
    int m, node;
    cin >> m;
    For (i, 1, n) {
		if (d[i] != 1) node = i;
	}
    while (m --) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if (c == 1) {
			if (s == t) {
				
			} else if (s != node && t != node) {
				
			}
		} else if (c == 2) {
            if (ox + oy == 1) cout << 1 << '\n';
            else if (ox + oy == 0) cout << 0 << '\n';
            else cout << dep[s] + dep[t] - 2 * dep[lca (s, t)] + 1 << '\n';
        } else if (c == 3 || c == 4) {
			
		} else if (c >= 5 && c <= 8) {
			gg[s] = 1;
			For (i, 1, n) ffa[i] = dep[i] = 0;
			For (i, 1, n) vv[i].clear ();
			dep[s] = 1;
			dffs (s);
			For (i, 1, n) sort (vv[i].begin (), vv[i].end (), greater<int> () );
			int aa = 1;
			For (i, 1, n) {
				if (i == t) continue;
				if (cmp (i, t) ) {
					++ aa;
				}
			}
			if (aa <= r) cout << 1 << '\n';
			else cout << 0 << '\n';
		}
    }
    return 0;
}
