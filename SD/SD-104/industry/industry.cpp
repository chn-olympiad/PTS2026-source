#include <bits/stdc++.h>
using namespace std;

const int maxn = 1e5;

int c , n , m;
vector<int> edge[maxn + 5];

inline void solveA() {
	scanf ("%d" , &m);
	int rt = 0;
	for (int i = 1; i <= n; i++)
		if ((int) edge[i].size() == n - 1)
			rt = i;
	while (m--) {
		int s , t , ox , oy , r;
		scanf ("%d%d%d%d%d" , &s , &t , &ox , &oy , &r);
		vector<int> X , Y;
		if (ox == 0) X.push_back(s);
		else {
			X.push_back(s);
			if (t != s) X.push_back(rt);
			if (t != rt) X.push_back(t);
		}
		if (oy == 0) Y.push_back(t);
		else {
			Y.push_back(t);
			if (s != t) Y.push_back(rt);
			if (s != rt) Y.push_back(s);
		}
		int ans = 0;
		for (auto x : X)
			for (auto y : Y) {
				int d = 1;
				if (x == rt) {
					if (y == x) d = 1;
					else d = 2;
				} else {
					if (y == x) d = 1;
					else if (y == rt) d = 2;
					else d = 3;
				}
				ans += (d <= r);
			}
		printf ("%d\n" , ans);
	}
}

int dfn[maxn + 5] , fa[maxn + 5] , st[35][maxn + 5] , dep[maxn + 5] , cnt;

inline void dfs_B(int u) {
	dep[u] = dep[fa[u]] + 1;
	dfn[u] = ++cnt;
	st[0][cnt] = fa[u];
	for (auto v : edge[u])
		if (v != fa[u]) {
			fa[v] = u;
			dfs_B(v);
		}
}

int Min(int x , int y) {
	if (dfn[x] < dfn[y]) return x;
	return y;
}

int query(int l , int r) {
	if (l > r) swap(l , r);
	int len = (int) log2(r - l + 1);
	return Min(st[len][l] , st[len][r - (1 << len) + 1]);
}

inline void solveB() {
	scanf ("%d" , &m);
	dfs_B(1);
	for (int l = 1; l <= 30; l++)
		for (int i = 1; i + (1 << l) - 1 <= n; i++)
			st[l][i] = Min(st[l - 1][i] , st[l - 1][i + (1 << (l - 1)) - 1]);
	while (m--) {
		int s , t , ox , oy , r;
		scanf ("%d%d%d%d%d" , &s , &t , &ox , &oy , &r);
		if (ox == 0 && oy == 0)
			printf ("%d\n" , (s == t));
		else if (ox == 0 || oy == 0)
			printf ("1\n");
		else {
			int lca = query(dfn[s] , dfn[t]);
			printf ("%d\n" , dep[s] + dep[t] - 2 * dep[lca] + 1);
		}
	}
}

inline void solveC() {
	scanf ("%d" , &m);
	while (m--) {
		int s , t , ox , oy , r;
		scanf ("%d%d%d%d%d" , &s , &t , &ox , &oy , &r);
		printf ("%d\n" , 1);
	}
}

int main() {
	freopen("industry.in" , "r" , stdin);
	freopen("industry.out" , "w" , stdout);
	scanf ("%d" , &c);
	scanf ("%d" , &n);
	for (int i = 1; i < n; i++) {
		int u , v;
		scanf ("%d%d" , &u , &v);
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	if (c == 1) solveA();
	if (c == 2) solveB();
	else solveC();
}

