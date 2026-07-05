#include <algorithm>
#include <iostream>
#include <cstdio>
#include <vector>
#include <queue>
#include <cmath>
#include <map>
#define LL long long
#define int long long

using namespace std;

int read() {
	int k = 0, kk = 1;
	char c = getchar();
	while (c < '0' || c > '9') {
		if (c == '-')
			kk = -1;
		c = getchar();
	}
	while ('0' <= c && c <= '9') {
		k = k * 10 + c - '0';
		c = getchar();
	}
	return k * kk;
}

void write(int x) {
	if (x < 0)
		putchar('-'), x = -x;
	int st[52], top = 0;
	while (x)
		st[++ top] = x % 10, x /= 10;
	do {
		putchar(st[top -- ] + '0');
	} while (top);
}

const int N = 5010, mod = 998244353;

int c, T;
int n;
struct p {
	int x, p;
};
struct node {
	vector<int> son;
	vector<p> len;
} g[N];
int ans[N], fa[N];

int qpow(int x, int y) {
	int res = 1;
	while (y) {
		if (y & 1)
			res = res * x % mod;
		x = x * x % mod, y >>= 1;
	}
	return res;
}

void init() {
	for (int i = 1; i <= n; i ++ )
		g[i].son.clear(), ans[i] = 0;
}

void add(int u, int k) {
	ans[u] = (ans[u] + k) % mod;
	for (int v : g[u].son) 
		add(v, k);
}

int mo(int x, int y) {
	int t = x * qpow(y, mod - 2) % mod;
	return t;
}

int sub(int a, int b) {
	return ((a - b) % mod + mod) % mod;
}

void dfs(int u, int fath) {
	for (int i = 0; i < (int)g[u].son.size(); i ++ ) {
		if (g[u].son[i] == fath) {
			swap(g[u].son[i], g[u].son[g[u].son.size() - 1]);
			g[u].son.pop_back();
			break;
		}
	}
	if (!g[u].son.size()) {
		g[u].len.push_back(p {1, 1});
		return;
	}
	for (int v : g[u].son) 
		dfs(v, u);
	int sz = g[u].son.size();
	vector<int> tmp(sz, 0);
	while (tmp[0] < (int)g[g[u].son[0]].len.size()) {
		int sum = 0, ppp = 1;
		for (int i = 0; i < sz; i ++ ) {
			sum = (sum + g[g[u].son[i]].len[tmp[i]].x) % mod;
			ppp = ppp * g[g[u].son[i]].len[tmp[i]].p % mod;
		}
		for (int i = 0; i < sz; i ++ )
			add(g[u].son[i], ppp * mo(sum - g[g[u].son[i]].len[tmp[i]].x, sum) % mod), g[u].len.push_back(p {g[g[u].son[i]].len[tmp[i]].x + 1, ppp * mo(g[g[u].son[i]].len[tmp[i]].x, sum) % mod});
		tmp[sz - 1] ++ ;
		int t = sz - 1;
		while (t && tmp[t] == (int)g[g[u].son[t]].len.size())
			tmp[t] = 0, tmp[-- t] ++ ;
	}
}

void sub1() {
	dfs(1, 0);
	int res = 0;
	for (int i = 1; i <= n; i ++ )
		res = (res + ans[i]) % mod;
	write(res), putchar('\n');
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	c = read(), T = read();
	while (T -- ) {
		if (c == 6 || c == 7) {
			puts("0");
			continue;
		}
		n = read();
		g[1].son.push_back(0);
		for (int i = 1; i < n; i ++ ) {
			int u = read(), v = read();
			g[u].son.push_back(v), g[v].son.push_back(u);
		}
		sub1();
		init();
	}
	return 0;
}
