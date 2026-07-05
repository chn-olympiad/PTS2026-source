#include <bits/stdc++.h>
using namespace std;

inline int read(void) {
	int x = 0, f = 1; char c = getchar();
	while (c < '0' || c > '9') {
		if (c == '-') f = -1;
		c = getchar();
	}
	while (c >= '0' && c <= '9') x = (x << 1) + (x << 3) + c - 48, c = getchar();
	return x * f;
}

const int p = 998244353;

int qpow (int x, int y = p - 2) {
	if (!y) return 1;
	int qp = qpow(x, y >> 1);
	return 1ll * qp * qp % p * (y & 1 ? x : 1) % p;
}
int qwq[10000];
unordered_map<int, int> inv2;
int c, t, n, u, v, ans, g[5005], inv[5005], f[5005][8192], s[5005][8192], dp[5005][5005], h[8192], _g1[5005], _g2[5005];
vector<int> nt[5005], son[5005];

void ntt (int *s, const int lmt) {
	if (lmt == 1)
		return;
	int w = qpow(3, (p - 1) / lmt);
	int s1[lmt >> 1], s2[lmt >> 1];
	for (int i = 0; i < lmt; i++)
		if (i & 1) s2[i >> 1] = s[i];
		else s1[i >> 1] = s[i];
	ntt(s1, lmt >> 1), ntt(s2, lmt >> 1);
	int mdf = 1;
	for (int i = 0; i < lmt >> 1; i++) s[i] = (s1[i] + 1ll * s2[i] * mdf % p) % p, mdf = 1ll * mdf * w % p;
	mdf = 1;
	for (int i = lmt >> 1; i < lmt; i++) s[i] = (s1[i - (lmt >> 1)] - 1ll * s2[i - (lmt >> 1)] * mdf % p + p) % p, mdf = 1ll * mdf * w % p;
}

void intt (int *s, const int lmt) {
	if (lmt == 1) return;
	int s1[lmt >> 1], s2[lmt >> 1];
	int w = qpow(3, (p - 1) / lmt), mdf = 1;
	for (int i = 0; i < lmt >> 1; i++) {
		s1[i] = 1ll * (s[i] + s[i + (lmt >> 1)]) * inv[2] % p;
		s2[i] = 1ll * (s[i] - s[i + (lmt >> 1)] + p) % p * inv[2] % p * inv2[mdf] % p;
		mdf = 1ll * mdf * w % p;
	}
	intt(s1, lmt >> 1), intt(s2, lmt >> 1);
	for (int i = 0; i < lmt; i++) s[i] = i & 1 ? s2[i >> 1] : s1[i >> 1];
}

void add (int &x, int y) {
	x = (x + y >= p) ? x + y - p : x + y;
}

void init (int x, int pre) {
	g[x] = 1;
	f[0][0] = s[0][0] = 1;
	int lst = 0;
	for (auto i : nt[x]) {
		if (i == pre) continue;
		son[x]. push_back(i);
		init(i, x);
		for (int j = 1; j <= g[i]; j++)
			for (int k = 0; k <= g[x]; k++)
				add(h[j + k], 1ll * dp[i][j] * f[lst][k] % p);
		_g1[i] = g[x];
		g[x] += g[i];
		for (int j = 1; j <= g[x]; j++) f[i][j] = h[j], h[j] = 0;
		lst = i;
	}
	lst = 0;
	int sum = 1;
	for (int i = nt[x]. size() - 1; i >= 0; i--) {
		if (nt[x][i] == pre) continue;
		for (int j = 1; j <= g[nt[x][i]]; j++)
			for (int k = 0; k <= sum; k++)
				add(h[j + k], 1ll * dp[nt[x][i]][j] * s[lst][k] % p);
		_g2[nt[x][i]] = sum;
		sum += g[nt[x][i]];
		for (int j = 1; j <= sum; j++) s[nt[x][i]][j] = h[j], h[j] = 0;
		lst = nt[x][i];
	}
	if (son[x]. size() <= 1) {
		if (son[x]. empty()) dp[x][1] = 1;
		else {
			for (int i = 1; i <= g[x]; i++) dp[x][i] = dp[son[x][0]][i - 1];
		}
		return;
	}
	for (int i = 0; i < son[x]. size(); i++) {
		int lmt = qwq[g[x] - g[son[x][i]] + 1];
		if (!i) {
			for (int j = 1; j <= g[x] - g[son[x][i]]; j++) h[j] = s[son[x][i + 1]][j];
		} else if (i == son[x]. size() - 1) {
			for (int j = 1; j <= g[x] - g[son[x][i]]; j++) h[j] = f[son[x][i - 1]][j];
		} else {
			ntt(f[son[x][i - 1]], lmt);
			ntt(s[son[x][i + 1]], lmt);
			for (int j = 0; j < lmt; j++) h[j] = 1ll * f[son[x][i - 1]][j] * s[son[x][i + 1]][j] % p;
			intt(h, lmt);
		}
		int sss = 0;
		for (int j = 1; j <= g[son[x][i]]; j++)
			for (int k = 1; k <= g[x] - g[son[x][i]]; k++)
				add(dp[x][j + 1], 1ll * j * inv[j + k] % p * dp[son[x][i]][j] % p * h[k] % p), (sss += 1ll * j * inv[j + k] % p * dp[son[x][i]][j] % p * h[k] % p) %= p;
		add(ans, (p + 1 - sss) % p * 1ll * g[son[x][i]] % p);
		for (int j = 0; j < lmt; j++) h[j] = 0;
	}
}

int main(void) {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	c = read(), t = read();
	inv2[1] = 1;
	for (int i = qpow(3, (p - 1) / 8192); i != 1; i = 1ll * i * qpow(3, (p - 1) / 8192) % p) inv2[i] = qpow(i);
	for (int i = 1; i <= 5000; i++) inv[i] = qpow(i);
	qwq[1] = 2;
	for (int i = 2; i <= 9000; i++) qwq[i] = qwq[i >> 1] << 1;
	while (t--) {
		n = read(), ans = 0;
		for (int i = 1; i <= n; i++) {
			nt[i]. clear(), son[i]. clear();
			for (int j = 1; j <= n; j++) dp[i][j] = 0;
			for (int j = 0; j <= qwq[n]; j++) f[i][j] = s[i][j] = 0;
		}
		for (int i = 1; i < n; i++) u = read(), v = read(), nt[u]. push_back(v), nt[v]. push_back(u);
		init(1, 0);
		printf("%d\n", ans);
	}
	return 0;
}
