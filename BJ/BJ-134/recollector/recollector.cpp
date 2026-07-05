#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 5005, mod = 998244353;
int c, T, n, sz[N], dep[N], mn[N], U[N], D[N];
ll ans, inv[N], f[N][N], pre[N][N], suf[N][N], sum[N], tmp[N];
vector<int> e[N];
ll qpow(ll a, ll q = mod - 2) {
	ll ans = 1;
	for (; q; q >>= 1) {
		if (q & 1) ans = ans * a % mod;
		a = a * a % mod;
	}
	return ans;
}
void dfs(int u, int fa) {
	sz[u] = 1, dep[u] = 0, mn[u] = 1e9; int cnt = 0, up = 0, dw = 0, ch = 0;
	for (register int i = 0; i < e[u].size(); i++) {int v = e[u][i]; if (v == fa) continue; dfs(v, u), sz[u] += sz[v], ch++;}
	pre[0][0] = 1;
	for (register int i = 0; i < e[u].size(); i++) {
		int v = e[u][i]; if (v == fa) continue;
		cnt++, dep[u] = max(dep[u], dep[v] + 1), mn[u] = min(mn[u], mn[v] + 1);
		for (register int j = dw; j <= up + dep[v]; j++) pre[cnt][j] = 0;
		for (register int j = dw + mn[v]; j <= up + dep[v]; j++) tmp[j] = 0;
		for (register int j = dw; j <= up; j++)
			for (register int k = mn[v]; k <= dep[v]; k++) (tmp[j + k] += pre[cnt - 1][j] * f[v][k] % mod) %= mod;
		up += dep[v], dw += mn[v];
		for (register int j = dw; j <= up; j++) pre[cnt][j] = tmp[j];
	}
	suf[cnt + 1][0] = 1, dw = up = 0;
	for (register int i = e[u].size() - 1; i >= 0; i--) {
		int v = e[u][i]; if (v == fa) continue;
		for (register int j = dw; j <= up + dep[v]; j++) suf[cnt][j] = 0;
		for (register int j = dw + mn[v]; j <= up + dep[v]; j++) tmp[j] = 0;
		for (register int j = dw; j <= up; j++)
			for (register int k = mn[v]; k <= dep[v]; k++) (tmp[j + k] += suf[cnt + 1][j] * f[v][k] % mod) %= mod;
		up += dep[v], dw += mn[v];
		for (register int j = dw; j <= up; j++) suf[cnt][j] = tmp[j];
		U[cnt] = up, D[cnt] = dw, cnt--;
	}
	cnt = 0, up = dw = 0;
	for (register int i = 0; i <= dep[u]; i++) f[u][i] = 0;
	for (register int i = 0; i < e[u].size(); i++) {
		int v = e[u][i]; if (v == fa) continue;
		for (register int i = 0; i <= sz[u] - sz[v]; i++) sum[i] = 0;
		cnt++;
		for (register int j = dw; j <= up; j++)
			for (register int k = (cnt == ch ? 0 : D[cnt + 1]); k <= (cnt == ch ? 0 : U[cnt + 1]); k++)
				(sum[j + k] += (cnt == 1 ? 1 : pre[cnt - 1][j]) * (cnt == ch ? 1 : suf[cnt + 1][k]) % mod) %= mod;
		ll all = 0;
		for (register int j = mn[v]; j <= dep[v]; j++) {
			if (!f[v][j]) continue;
			ll now = 0;
			for (register int k = dw + (cnt == ch ? 0 : D[cnt + 1]); k <= up + (cnt == ch ? 0 : U[cnt + 1]); k++) (now += f[v][j] * sum[k] % mod * j % mod * inv[j + k] % mod) %= mod;
			(f[u][j + 1] += now) %= mod, (all += now) %= mod;
		}
		(ans += (1 - all + mod) * sz[v] % mod) %= mod, up += dep[v], dw += mn[v];
	}
	if (sz[u] == 1) f[u][1] = 1, dep[u] = mn[u] = 1;
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> c >> T;
	for (int i = 1; i <= 5e3; i++) inv[i] = qpow(i);
	while (T--) {
		cin >> n;
		for (register int i = 1; i <= n; i++) e[i].clear();
		for (register int i = 1, u, v; i < n; i++) cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
		ans = 0, dfs(1, 0), cout << ans << '\n';
	}
	return 0;
}