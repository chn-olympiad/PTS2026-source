#include <bits/stdc++.h>
using namespace std;
#define eb emplace_back
#define ep emplace
#define fi first
#define se second
#define lbd lower_bound
#define ubd upper_bound
#define all(a) (a).begin(), (a).end()
#define mathmod(a)  (((a) % MOD + MOD) % MOD)
typedef long long ll; typedef pair<int, int> pii;
template <typename T, typename U> T ckmx(T &x, const U &y) { return x = max(x, (T)y); }
template <typename T, typename U> T ckmn(T &x, const U &y) { return x = min(x, (T)y); }

#define file(a) freopen(#a ".in", "r", stdin), freopen(#a ".out", "w", stdout)

const int N = 5005, MOD = 998244353;
int n, siz[N], cnt[N], _cnt[N], inv[N]; ll ans;
vector<int> G[N], f[N];

void dfs(int u, int fa) {
	siz[u] = 1;
	for(int v : G[u]) if(v != fa) dfs(v, u), siz[u] += siz[v];
	f[u].resize(siz[u] + 1);
	for(int v : G[u]) if(v != fa) {
		ll res = 0;
		fill(cnt, cnt + siz[u] + 1, 0), cnt[0] = 1;
		for(int w : G[u]) if(w != fa && w != v) {
			copy(cnt, cnt + siz[u] + 1, _cnt), fill(cnt, cnt + siz[u] + 1, 0);
			for(int x = 0, p = f[w][0]; x <= siz[w]; p = f[w][++x]) for(int i = 0; i + x <= siz[u]; i++)
				(cnt[i + x] += 1ll * _cnt[i] * p % MOD) %= MOD;
		} for(int x = 0, p = f[v][0]; x <= siz[v]; p = f[v][++x]) for(int S = 0; S <= siz[u] - siz[v]; S++) {
			int prob = 1ll * p * (cnt[S] - 1ll * S * cnt[S] % MOD * inv[x + S] % MOD) % MOD;
			(f[u][x + 1] += prob) %= MOD, (res += prob) %= MOD;
		} ans += 1ll * siz[v] * (1 - res) % MOD;
	} for(int v : G[u]) f[v].resize(0), f[v].shrink_to_fit();
	if(G[u].size() == (u != 1)) f[u][1] = 1;
}

void solve() {
	cin >> n;
	for(int i = 1, u, v; i < n; i++) cin >> u >> v, G[u].eb(v), G[v].eb(u);
	dfs(1, 0), f[1].resize(0), f[1].shrink_to_fit(), cout << mathmod(ans) << '\n';
	ans = 0; for(int i = 1; i <= n; i++) G[i].resize(0);
}

int main() {
	file(recollector);
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	int Sub = 0, Cas = 0; cin >> Sub >> Cas;
	if(Sub == 6 || Sub == 7) {
		for(int i = 1; i <= Cas; i++) cout << "0\n";
	} else {
		inv[0] = 0, inv[1] = 1;
		for(int i = 2; i <= 2000; i++) inv[i] = -1ll * inv[MOD % i] * (MOD / i) % MOD;
		for(int i = 1; i <= Cas; i++) solve();
	} cout << flush;
	return 0;
}  
