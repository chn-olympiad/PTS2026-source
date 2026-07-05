#include <bits/stdc++.h>
using namespace std;

const int N = 1e5;

int n;
vector<int> t[N+5];

int deg[N+5];

int fa[N+5][20], dep[N+5];

void prework(int u, int p)
{
	fa[u][0] = p;
	dep[u] = dep[p] + 1;
	for (int i = 1; fa[u][i - 1]; i++) fa[u][i] = fa[fa[u][i - 1]][i - 1];
	for (auto v : t[u]) {
		if (v != p) prework(v, u);
	}
}

int lca(int x, int y)
{
	if (dep[x] < dep[y]) swap(x, y);
	for (int d = dep[x] - dep[y], i = 0; d; d >>= 1, i++) if (d & 1) x = fa[x][i];
	if (x == y) return y;
	for (int i = 18; i >= 0; i--) if (fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i];
	return fa[x][0];
}

int main(void)
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);

	int cid;
	scanf("%d %d", &cid, &n);
	for (int i = 1; i < n; i++) {
		int u, v;
		scanf("%d %d", &u, &v);
		t[u].push_back(v);
		t[v].push_back(u);
		deg[u]++;
		deg[v]++;
	}

	int x = 0;
	for (int i = 1; i <= n; i++) if (deg[i] == n - 1) { x = i; break; }

	prework(1, 0);

	int m;
	scanf("%d", &m);
	while (m--) {
		int s, t, ox, oy, r;
		scanf("%d %d %d %d %d", &s, &t, &ox, &oy, &r);
		if (cid == 1) {
			vector<int> A, B;
			if (ox == 0) A.push_back(s);
			else {
				if (s != x) A.push_back(s);
				A.push_back(x);
				if (t != x) A.push_back(t);
			}

			if (oy == 0) B.push_back(t);
			else {
				if (s != x) B.push_back(s);
				B.push_back(x);
				if (t != x) B.push_back(t);
			}
			
			int ans = 0;
			for (auto u : A)
				for (auto v : B) {
					if (u == x) {
						if (v == x) ans += 1 <= r ? 1 : 0;
						else ans += 2 <= r ? 1 : 0;
					} else {
						if (v == u) ans += 1 <= r ? 1 : 0;
						else if (v == x) ans += 2 <= r ? 1 : 0;//printf(2 <= r ? "1" : "0");
						else ans += 3 <= r ? 1 : 0;
					}
				}
			printf("%d\n", ans);
		} else if (r == 1) {
			if (ox == 0 && oy == 0) printf("%d\n", s == t);
			else if (ox == 0 || oy == 0) printf("1\n");
			else {
				printf("%d\n", dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1);
			}
		} else puts("0");
	}

	fclose(stdin);
	fclose(stdout);
	return 0;
}

