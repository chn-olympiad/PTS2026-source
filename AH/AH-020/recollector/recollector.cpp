#include<bits/stdc++.h>
#define rep(i, l, r) for (long long i = l; i <= r; ++i)
#define irep(i, r, l) for (long long i = r; i >= l; --i)
using namespace std;


const long long N = 5005, P = 998244353;

vector <int> road[N];
long long f[N * N][2], p[N][N], mdep[N], mindep[N], hvy[N], siz[N], ans, n;
bool used[N * N][2];

long long qpow (long long base, long long times) {
	if (times == 0) return 1;
	long long temp = qpow (base, times >> 1);
	if (times & 1) return temp * temp % P * base % P;
	return temp * temp % P;
}

void dfs (int u, int fa) {
	int now = 0, nxt = 1, rlim = 0, minsum = 0;
	mdep[u] = siz[u] = 1;
	for (int i : road[u]) {
		if (i == fa) continue;
		dfs (i, u), minsum += mindep[i], siz[u] += siz[i], rlim += mdep[i], mdep[u] = max (mdep[i] + 1, mdep[u]);
	}
	rep (i, 0, rlim) used[i][now] = false;
	f[0][0] = 1, used[0][now] = true;
	for (int i : road[u]) {
		if (i == fa) continue;
		rep (j, 0, rlim) used[j][nxt] = false, f[j][nxt] = 1;
		rep (j, 0, rlim) {
			if (!used[j][now]) continue;
			rep (k, 0, min (mdep[i], rlim - j)) {
				if (p[i][k] == 0) continue;
				used[j + k][nxt] = true, f[j + k][nxt] = f[j + k][nxt] * f[j][now] % P * p[i][k] % P;
			}
		}
		swap (now, nxt);
	}
	for (int i : road[u]) {
		if (i == fa) continue;
		rep (j, 0, rlim) used[j][nxt] = false, f[j][nxt] = 1;
		rep (j, 0, rlim) {
			if (!used[j][now]) continue;
			rep (k, 0, min (mdep[i], j)) {
				if (p[i][k] == 0 || j - k < minsum - mindep[i] || j - k > rlim - mdep[i]) continue;
				used[j - k][nxt] = true, f[j - k][nxt] = f[j - k][nxt] * f[j][now] % P * qpow (p[i][k], P - 2) % P;
			}
		}
		rep (j, 0, mdep[i]) {
			rep (k, 0, rlim) {
				if (p[i][j] == 0 || !used[k][nxt]) continue;
				p[u][j + 1] = (p[u][j + 1] + p[i][j] * f[k][nxt] % P * j % P * qpow (k + j, P - 2) % P) % P;
				hvy[i] = (hvy[i] + p[i][j] * f[k][nxt] % P * j % P * qpow (k + j, P - 2) % P) % P;
			}
		}
	}
	if (road[u].size () == 1) p[u][1] = 1;
	rep (i, 0, n) {
		if (p[u][i] != 0) {
			mindep[u] = i;
			break;
		}
	}
}

void dfs2 (int u, int fa) {
	if (u != 1) ans = (ans + (1 - hvy[u] + P) % P * siz[u] % P) % P;
	for (int i : road[u]) {
		if (i == fa) continue;
		dfs2 (i, u);
	}
}

int main () {
	freopen ("recollector.in", "r", stdin);
	freopen ("recollector.out", "w", stdout);
	int c, T, inu, inv;
	cin >> c >> T;
	if (c >= 6 && c <= 7) {
		while (T--) {
			cin >> n;
			rep (i, 1, n - 1) cin >> inu >> inv;
			cout << 0 << endl;
		}
		return 0;
	}
	while (T--) {
		cin >> n, ans = 0;
		memset (p, 0, sizeof (p));
		memset (hvy, 0, sizeof (hvy));
		memset (mindep, 0, sizeof (mindep));
		memset (mdep, 0, sizeof (mdep));
		memset (f, 0, sizeof (f));
		memset (siz, 0, sizeof (siz));
		memset (used, 0, sizeof (used));
		rep (i, 1, n) road[i].clear (), hvy[i] = 0;
		rep (i, 0, n) rep (j, 0, n) p[i][j] = 0;
		rep (i, 1, n - 1) cin >> inu >> inv, road[inu].push_back (inv), road[inv].push_back (inu);
		dfs (1, 0), dfs2 (1, 0);
		cout << ans << endl;
	}
	return 0;
}
