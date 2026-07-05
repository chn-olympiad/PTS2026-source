// Calm down.
// Think TWICE, code ONCE.
#include<bits/stdc++.h>
#define pb push_back
#define popcount __builtin_popcountll
#define debug printf("Passed line %d\n", __LINE__)

using namespace std;
typedef long long ll;
typedef vector<int> vint;
typedef pair<int, int> PII;

template<typename T> inline void read(T &x){
	x = 0; bool F = 0; char c = getchar();
	for (;!isdigit(c);c = getchar()) if (c == '-') F = 1;
	for (;isdigit(c);c = getchar()) x = x*10+(c^48);
	if (F) x = -x;
}

template<typename T1, typename ...T2> inline void read(T1 &x, T2 &...y){read(x), read(y...);}

template<typename T> inline void checkmax(T &x, const T &y){if (x<y) x = y;}

template<typename T> inline void checkmin(T &x, const T &y){if (x>y) x = y;}

const int N = 5005;
const ll MOD = 998244353;
ll dp[N][N], f[N], g[N], tmp[N], inv[N], ans; // f: conv of son
int sz[N], len[N], sum[N], n; // sum: max id of dp
vint to[N];

inline ll qpow(ll x, ll y){
	ll ans = 1;
	while (y){
		if (y&1) (ans *= x) %= MOD;
		(x *= x) %= MOD, y >>= 1;
	}
	return ans;
}

inline void get_inv(ll d[], int sz){ // f / d
	memcpy(tmp, f, sizeof(f)); int p = 0; ll inv;
	memset(g, 0, sizeof(g));
	for (int i = 0;i<=sz;i++) if (d[i]) p = i;
	inv = qpow(d[p], MOD-2);
	for (int i = sz-p;i>=0;i--){
		g[i] = tmp[i+p]*inv%MOD;
		if (!g[i]) continue;
		for (int j = 1;j<=p;j++) (tmp[i+j] += (MOD-g[i])*d[j]) %= MOD;
	}
}

void dfs(int u, int fa){
	sz[u] = 1, len[u] = sum[u] = 0;
	for (int v: to[u]) if (v!=fa) dfs(v, u), checkmax(len[u], len[v]);
	memset(f, 0, sizeof(f)), f[0] = 1; len[u]++;
	for (int v: to[u]){
		if (v == fa) continue;
		memcpy(g, f, sizeof(g));
		memset(f, 0, sizeof(f));
		for (int i = 0;i<=sum[u];i++){
			for (int j = 1;j<=len[v];j++){
				(f[i+j] += g[i]*dp[v][j]) %= MOD;
			}
		}
		sz[u] += sz[v];
		sum[u] += len[v];
	}
	ll mul;
	for (int v: to[u]){
		if (v == fa) continue;
		get_inv(dp[v], sum[u]);
		for (int j = 1;j<=len[v];j++){ // dp[v][j]
			for (int k = 0;k<=sum[u]-len[v];k++){ // g[k]
				mul = dp[v][j]*g[k]%MOD*inv[j+k]%MOD*j%MOD;
				(dp[u][j+1] += mul) %= MOD;
				(ans += sz[v]*mul) %= MOD;
			}
		}
	}
	if (u!=1 && to[u].size() == 1) dp[u][1] = 1;
}

inline void solve(){
	read(n); memset(dp, 0, sizeof(dp)), ans = 0; int u, v;
	for (int i = 1;i<=n;i++) to[i].clear();
	for (int i = 1;i<n;i++) read(u, v), to[u].pb(v), to[v].pb(u);
	dfs(1, 0); ans = MOD-ans;
	for (int i = 2;i<=n;i++) ans += sz[i];
	printf("%lld\n", ans%MOD);
}

int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	inv[1] = 1; for (int i = 2;i<N;i++) inv[i] = inv[MOD%i]*(MOD-MOD/i)%MOD;
	int c, t; read(c, t); while (t--) solve();
	return 0;
}