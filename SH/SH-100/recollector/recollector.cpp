#include <bits/stdc++.h>
#define endl '\n'
#define ll long long
using namespace std;
bool M1;
const int N = 5010;
const ll MOD = 998244353;
ll c, T, n, ans, sz[N], dist[N], tb[N][N], f[N][N], h[N];
vector<int> G[N];
vector<ll> pdp[N], sdp[N];
inline void Add(ll &x, ll y) { if ((x += y) >= MOD) x -= MOD; }
inline void Sub(ll &x, ll y) { if ((x -= y) < 0) x += MOD; }
inline void Mul(ll &x, ll y) { x = x * y % MOD; }
ll adds(ll x, ll y) { return x + y >= MOD ? x + y - MOD : x + y; }
ll decs(ll x, ll y) { return x >= y ? x - y : x - y + MOD; }
ll muls(ll x, ll y) { return x * y % MOD; }
ll fp(ll x, ll y){
	ll res = 1;
	for ( ; y; Mul(x, x), y >>= 1){
		if (y & 1) Mul(res, x);
	}
	return res;
}
ll Inv(ll x) { return fp(x, MOD - 2); }
void Div(ll &x, ll y) { x = x * fp(y, MOD - 2) % MOD; }
ll divs(ll x, ll y) { return x * fp(y, MOD - 2) % MOD; }
void dfs(int u, int fno){
	sz[u] = dist[u] = 1;
	if (G[u].size() - (fno != 0) == 0){
		return f[u][1] = 1, void();
	}
	for (int v : G[u]){
		if (v == fno) continue;
		dfs(v, u), sz[u] += sz[v];
		dist[u] = max(dist[v] + 1, dist[u]);
	}
	vector<ll> pre(G[u].size() + 5, 0);
	vector<ll> suf(G[u].size() + 5, 0);
	pdp[0].resize(1), pdp[0][0] = 1;
	for (int i = 1; i <= G[u].size(); i++){
		int v = G[u][i - 1];
		if (v == fno){
			pre[i] = pre[i - 1], pdp[i].resize(pre[i] + 1);
			for (int j = 0; j <= pre[i]; pdp[i][j] = pdp[i - 1][j], ++ j) ;
			continue;
		}
		pre[i] = pre[i - 1] + dist[v], pdp[i].resize(pre[i] + 1);
		for (int j = 0; j <= pre[i]; pdp[i][j ++] = 0 ) ;
		for (int j = 0; j <= pre[i - 1]; j++){
			for (int k = 1; k <= dist[v]; k++){
				Add(pdp[i][j + k], muls(pdp[i - 1][j], f[v][k]));
			}
		}
	}
	sdp[G[u].size() + 1].resize(1), sdp[G[u].size() + 1][0] = 1;
	for (int i = G[u].size(); i >= 1; i--){
		int v = G[u][i - 1];
		if (v == fno){
			suf[i] = suf[i + 1], sdp[i].resize(suf[i] + 1);
			for (int j = 0; j <= suf[i]; sdp[i][j] = sdp[i + 1][j], ++ j) ;
			continue;
		}
		suf[i] = suf[i + 1] + dist[v], sdp[i].resize(suf[i] + 1);
		for (int j = 0; j <= suf[i]; sdp[i][j ++] = 0 ) ;
		for (int j = 0; j <= suf[i + 1]; j++){
			for (int k = 1; k <= dist[v]; k++){
				Add(sdp[i][j + k], muls(sdp[i + 1][j], f[v][k]));
			}
		}
	}
	for (int i = 1; i <= G[u].size(); i++){
		int v = G[u][i - 1];
		if (v == fno) continue;
		for (int j = 0; j <= pre[i - 1] + suf[i + 1]; h[j ++] = 0 ) ;
		for (int j = 0; j <= pre[i - 1]; j++){
			for (int k = 0; k <= suf[i + 1]; k++){
				Add(h[j + k], muls(pdp[i - 1][j], sdp[i + 1][k]));
			}
		}
		for (int j = 0; j <= pre[i - 1] + suf[i + 1]; j++){
			for (int k = 1; k <= dist[v]; k++){
				Add(f[u][k + 1], muls(muls(f[v][k], h[j]), tb[k][j + k]));
				Add(ans, muls(sz[v], muls(muls(f[v][k], h[j]), tb[j][j + k])));
			}
		}
		for (int j = 1; j <= dist[v]; f[v][j ++] = 0 ) ;
	}
}
bool M2;
signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cerr << 1.0 * fabs(&M1 - &M2) / 1024 / 1024 << " MB\n" ;
	cin >> c >> T;
	for (int i = 1; i <= 5000; i++){
		ll inv = Inv(i);
		for (int j = 1; j <= i; tb[j][i] = muls(j, inv), ++ j) ;
	}
	while (T --> 0){
		cin >> n;
		for (int i = 1; i <= n; G[i ++].clear() ) ;
		for (int i = 1, u, v; i < n; i++){
			cin >> u >> v, G[u].push_back(v), G[v].push_back(u);
		}
		ans = 0, dfs(1, 0), cout << ans << endl;
		for (int i = 0; i <= dist[1]; f[1][i ++] = 0 ) ;
	}
	cerr << 1000 * clock() / CLOCKS_PER_SEC << " MS\n" ;
	return 0;
}