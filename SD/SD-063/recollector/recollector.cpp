#include <iostream>
#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;
using ll = long long;
namespace FastIO {
const int SIZ = 1 << 20;
char buf[SIZ], *nw, *ed;
#ifdef use_fread
inline char getchar() {
	if (nw == ed) nw = buf, ed = buf + fread(buf, sizeof(char), sizeof buf, stdin);
	return *(nw++);
}
#endif
inline ll read() {
	ll x = 0, f = 1;
	char ch = getchar();
	while (!isdigit(ch)) {
		if (ch == '-') f = -1;
		ch = getchar();
	}
	while (isdigit(ch)) {
		x = (x << 3) + (x << 1) + ch - 48;
		ch = getchar();
	}
	return x * f;
}
}
using FastIO::read;
const int N = 510, MD = 998244353;
inline ll fast(ll n, ll p) {
	if (p == 1) return n;
	ll res = fast(n, p >> 1);
	if (p & 1) return res * res % MD * n % MD;
	else return res * res % MD;
}
ll siz[N], dep[N], f[N][N], p[N][N], tmp[N][N][2], tmpf[N][N][2], h[N];
vector<int> e[N];
inline void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1;
	for (auto v : e[u]) {
		if (v == fa) continue;
		dfs(v, u);
		h[u] = max(h[u], h[v] + 1);
	}
	if (u != 1 && e[u].size() == 1) return p[u][1] = f[u][1] = 1, h[u] = 1, void();
	for (int i = 1; i <= h[u]; i++) {
		memset(tmp, 0, sizeof(tmp));
		memset(tmpf, 0, sizeof(tmpf));
		tmp[0][0][0] = 1;
		int tot = 0, cnt = 0;
		for (auto v : e[u]) {
			if (v == fa) continue;
			for (int j = tot; j >= 0; j--) {
				for (int k = 1; k <= h[v]; k++) {
					tmp[cnt + 1][j + k][1] += tmp[cnt][j][1] * p[v][k] % MD;
					tmp[cnt + 1][j + k][0] += tmp[cnt][j][0] * p[v][k] % MD;
					tmpf[cnt + 1][j + k][1] += tmpf[cnt][j][1] + p[v][k] * (f[v][k] + 1) % MD;
					tmpf[cnt + 1][j + k][0] += tmpf[cnt][j][0] + p[v][k] * (f[v][k] + 1) % MD;
					if (k == i)  {
						tmp[cnt + 1][j + k][1] += tmp[cnt][j][0] * p[v][k] % MD * i % MD;
						tmpf[cnt + 1][j + k][1] += tmpf[cnt][j][0] + p[v][k] * f[v][k] % MD * i % MD;
					}
					tmp[cnt + 1][j + k][0] %= MD, tmp[cnt + 1][j + k][1] %= MD;
					tmpf[cnt + 1][j + k][0] %= MD, tmpf[cnt + 1][j + k][1] %= MD;
				}
			}
			tot += h[v];
			cnt++;
		}
		cout << u << " " << i << " " << tot << " Calc fine." << endl;
		for (int i = 1; i <= tot; i++) cout << tmp[cnt][i][0] << " " << tmp[cnt][i][1] << endl;
		for (int k = 1; k <= tot; k++) p[u][i + 1] += fast(k, MD - 2) * tmp[cnt][k][1] % MD;
		p[u][i + 1] %= MD;
		cout << u << " " << i + 1 << " " << p[u][i + 1] << endl;
	}
	cout << endl;
}
int main() {
	int n = read();
	for (int i = 1; i < n; i++) {
		int u = read(), v = read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1, 0);
}
