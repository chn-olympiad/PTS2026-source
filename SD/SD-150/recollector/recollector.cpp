#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
const int N = 5010;
typedef unsigned long long ull;

int read() {
	int x = 0, f = 1; char c = getchar();
	while (c < '0' || c > '9') {
		if (c == '-') f = -1;
		c = getchar();
	}
	while ('0' <= c && c <= '9') {
		x = (x << 3) + (x << 1) + c - '0';
		c = getchar();
	}
	return x * f;
}

ull qpow(ull x, int t) {
	ull res = 1;
	while (t) {
		if (t & 1) {
			res = (res * x) % MOD;
		}
		x = (x * x) % MOD;
		t >>= 1;
	}
	return res;
}

ull rev(ull x) {
	return qpow(x, MOD - 2);
}

int n;
ull val[N][N], pf[N], pos[N][N];
vector<int> edge[N];
int stk[N][N], cx[N];

void calc(int t, ull p, ull x, int sz, int si) {
	if (t > sz) {
		for (int i = 1; i <= sz; ++i) {
			pf[stk[si][i]] = (pf[stk[si][i]] + (((p * rev(x)) % MOD) * cx[i]) % MOD) % MOD;
		}
		return;
	}
	for (int i = 1; i <= val[stk[si][t]][0]; ++i) {
		cx[t] = i;
		calc(t + 1, (p * val[stk[si][t]][i]) % MOD, x + i, sz, si);
	}
}

void dfs1(int x, int fa) {
	int sz = 0;
	for (auto v : edge[x]) {
		if (v == fa) continue;
		dfs1(v, x);
		stk[x][++sz] = v;
	}
	if (sz == 0) {
		val[x][0] = 1;
		val[x][1] = 1;
		return;
	}
	calc(1, 1, 0, sz, x);
	for (auto v : edge[x]) {
		for (int i = 1; i <= val[v][0]; ++i) {
			val[x][i + 1] = (val[x][i + 1] + pf[v] * val[v][i]) % MOD;
		}
		val[x][0] = max(val[x][0], val[v][0] + 1);
	}
}

void dfs2(int x, int fa) {
	for (int i = 0; i <= pos[fa][5008]; ++i) {
		pos[x][i] = (pos[x][i] + (pos[fa][i] * pf[x]) % MOD) % MOD;
		pos[x][i + 1] = (pos[x][i + 1] + (pos[fa][i] * (MOD + 1 - pf[x]) % MOD) % MOD) % MOD;
	}
	pos[x][5008] = pos[fa][5008] + 1;
	for (auto v : edge[x]) {
		if (v == fa) continue;
		dfs2(v, x);
	}
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int C = read(), T = read();
	while (T--) {
		n = read();
		for (int i = 1; i <= n; ++i)
			edge[i].clear();
		memset(val, 0, sizeof(val));
		memset(pf, 0, sizeof(pf));
		memset(pos, 0, sizeof pos);
		memset(stk, 0, sizeof stk);
		memset(cx, 0, sizeof cx);
		for (int i = 1; i < n; ++i) {
			int u = read(), v = read();
			edge[u].push_back(v);
			edge[v].push_back(u);
		}
		dfs1(1, 0);
		pos[1][0] = 1;
		dfs2(1, 0);
		ull res = 0;
		for (int i = 1; i <= n; ++i) {
			ull ans = 0;
			for (int j = 1; j <= pos[i][5008]; ++j) {
				ans = (ans + (pos[i][j] * j) % MOD) % MOD;
			}
			res = (res + ans) % MOD;
		}
		printf("%llu\n", res);
	}
	return 0;
}
