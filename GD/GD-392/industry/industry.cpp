#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
vector <int> v[N], sub[N];
int f[N], a[N], b[N], s[N];
int rk[15][15];
bool cmp(int x, int y) {
	int cx = 0, cy = 0;
	for (int s : sub[x]) if (s != x) a[++cx] = s;
	for (int s : sub[y]) if (s != y) b[++cy] = s;
	if (!cx || !cy) return !cx && cy;
	sort(a + 1, a + cx + 1, cmp), sort(b + 1, b + cy + 1, cmp);
	for (int i = 1; i <= min(cx, cy); i++)
		if (cmp(a[i], b[i])) return 1;
	return cx < cy;
}
void dfs(int x, int fa) {
	sub[x].clear();
	for (auto y : v[x]) if (y != fa) {
		dfs(y, x);
		for (auto z : sub[y]) sub[x].push_back(z);
	}
	sub[x].push_back(x);
}
int dep[N], st[N][20];
void getdep(int x, int fa) {
	dep[x] = dep[fa] + 1;
	st[x][0] = fa;
	for (int i = 1; i < 20; i++)
		st[x][i] = st[st[x][i - 1]][i - 1];
	for (auto y : v[x]) if (y != fa) getdep(y, x);
}
int LCA(int x, int y) {
	if (dep[x] < dep[y]) swap(x, y);
	for (int i = 19; ~i; i--)
		if (dep[st[x][i]] >= dep[y])
			x = st[x][i];
	if (x == y) return x;
	for (int i = 19; ~i; i--)
		if (st[x][i] != st[y][i])
			x = st[x][i], y = st[y][i];
	return st[x][0];
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int id, n, q, x, y, o1, o2, z;
	scanf("%d%d", &id, &n);
	for (int i = 1; i < n; i++)
		scanf("%d%d", &x, &y),
		v[x].push_back(y),
		v[y].push_back(x);
	scanf("%d", &q);
	if (id == 5 || id == 6) {
		for (int i = 1; i <= n; i++) {
			dfs(i, 0);
			for (int j = 1; j <= n; j++)
				s[j] = j;
			sort(s + 1, s + n + 1, cmp);
			rk[i][s[n]] = 1;
			for (int j = n - 1; j; j--)
				if (cmp(s[j + 1], s[j]))
					rk[i][s[j]] = rk[i][s[j + 1]] + 1;
				else rk[i][s[j]] = rk[i][s[j + 1]];
		}
		while (q--)
			scanf("%d%d%*d%*d%d", &x, &y, &z),
			puts(rk[x][y] <= z ? "1" : "0");
	} else if (id == 2) {
		getdep(1, 0);
		while (q--) {
			scanf("%d%d%d%d%*d", &x, &y, &o1, &o2);
			if (!o1 && !o2) puts(x == y ? "1" : "0");
			else if (o1 && o2) {
				int t = LCA(x, y);
				printf("%d\n", dep[x] + dep[y] - dep[t] - dep[st[t][0]]);
			} else puts("1");
		}
	}
	return 0;
}
