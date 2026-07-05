//如果有人看到这份代码，可以帮我调一下点 2 的部分吗？我真的尽力了但还是连 100 分都没拿到 
#include <bits/stdc++.h>
using namespace std;
const int maxn = 1e5 + 10;
int h[maxn], f[20][maxn];
vector <int> e[maxn];
void get_hight(int x, int fr) {
	h[x] = h[fr] + 1, f[0][x] = fr;
	for (auto i : e[x]) if (i != fr) get_hight(i, x);
}
int LCA(int x, int y) {
	if (h[x] > h[y]) swap(x, y);
	for (int k = 19; k >= 0; k--)
		if ((h[x] - h[y]) & (1 << k)) y = f[k][y];
	if (x == y) return x;
	for (int k = 19; k >= 0; k--)
		if (h[f[k][y]] != h[f[k][x]]) y = f[k][y], x = f[k][x];
	return f[0][x];
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c, n, m;
	scanf("%d%d", &c, &n);
	for (int i = 1; i < n; i++) {
		int u, v;
		scanf("%d%d", &u, &v);
		e[u].push_back(v), e[v].push_back(u);
	}
	get_hight(1, 0);
	for (int i = 1; i < 20; i++)
		for (int j = 1; j <= n; j++)
			f[i][j] = f[i - 1][f[i - 1][j]];
	scanf("%d", &m);
	int rot = 0;
	for (int i = 1; i <= n; i++) if (e[i].size() > e[rot].size()) rot = i; 
	for (int i = 1; i <= m; i++) {
		int s, t, os, ot, r;
		scanf("%d%d%d%d%d", &s, &t, &os, &ot, &r);
		if (c == 2) {
			if (os == 0 && ot == 0) printf("%d\n", s == t);
			if (os ^ ot == 1) printf("1\n");
			if (os == 1 && ot == 1) printf("%d\n", h[s] + h[t] - 2 * h[LCA(s, t)] + 1);
		}
		if (c == 1) {
			if (os == 0 && ot == 0) {
				if (s == rot && t == rot) printf("%d\n", r >= 1);
				else if (s == rot || t == rot) printf("%d\n", r >= 2);
				else printf("%d\n", r >= 3);
			}
			if (os ^ot == 1) {
				if (s == rot && t == rot) printf("%d\n", r >= 1);
				else if (s == rot || t == rot) printf("%d\n", min(r, 2));
				else printf("%d\n", min(r, 3));
			}
			if (os == 1 && ot == 1) {
				if (s == rot && t == rot) printf("%d\n", r >= 1);
				else if (s == rot || t == rot) printf("%d\n", 2 * min(r, 2));
				else printf("%d\n", 3 * (r >= 1) + 4 * (r >= 2) + 2 * (r >= 3)); 
			}
		}
	}
	return 0;
}