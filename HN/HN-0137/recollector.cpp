#include<bits/stdc++.h>

using namespace std;

const int N = 5005, mod = 998244353;

int n, u, v, sz[N], dp[N][N], wyt[N], ans, sum1[N], sum2[N], gg[N][N], sz2[N], pk1[N], pk2[N], dp2[N][N], dp3[N][N], f[N][N], wyq[N], inv[N];
vector<int>g[N];

int Pow(int a, int b){
	int res = 1;
	for(; b; b >>= 1, a = 1ll * a * a % mod){
		if(b & 1)res = 1ll * res * a % mod;
	}
	return res;
}

void dfs(int x, int fa){
	sz[x] = 1;
	sz2[x] = 1;
	dp[x][0] = 1, dp2[x][0] = 1;
	vector<int>e;
	for(auto v : g[x]){
		if(v == fa)continue;
		dfs(v, x);
		for(int k = 0; k <= n; k++){
			gg[v][k] = dp[x][k];
			f[x][k] = 0;
		}
		e.push_back(v);
		pk1[v] = sz[x];
		for(int j = 0; j <= sz[x]; j++){
			for(int k = 0; k <= sz[v]; k++){
				f[x][j + k] = (f[x][j + k] + 1ll * dp[x][j] * dp3[v][k] % mod) % mod;
			}
		}
		for(int k = 0; k <= n; k++){
			dp[x][k] = f[x][k];
		}
		sz[x] += sz[v];
	}
	for(int i = (int)e.size() - 1; ~i; i--){
		int v = e[i];
		pk2[v] = sz2[x];
		for(int j = 0; j <= n; ++j)wyq[j] = 0;
		for(int j = 0; j <= pk1[v]; j++){
			for(int k = 0; k <= pk2[v]; k++){
				wyq[j + k] = (wyq[j + k] + 1ll * gg[v][j] * dp2[x][k] % mod) % mod;
			}
		}
		//cout << "!!!" << i << '\n';
		for(int j = 0; j <= pk1[v] + pk2[v]; j++){
			for(int k = 0; k <= sz[v]; ++k){
				ans = (ans + 1ll * wyq[j] * dp3[v][k] % mod * j % mod * inv[j + k] % mod * sz[v] % mod) % mod;
				//cout << wyq[j] << ' ' << dp3[v][k] << '\n';
				dp3[x][k + 1] = (dp3[x][k + 1] + 1ll * wyq[j] * dp3[v][k] % mod * k % mod * inv[j + k] % mod % mod) % mod;
			}
		}
		for(int k = 0; k <= n; k++){
			//g[v][k] = dp[x][k];
			f[x][k] = 0;
		}
		for(int j = 0; j <= sz[x]; j++){
			for(int k = 0; k <= sz[v]; k++){
				f[x][j + k] = (f[x][j + k] + 1ll * dp2[x][j] * dp3[v][k] % mod) % mod;
			}
		}
		for(int k = 0; k <= n; k++){
			dp2[x][k] = f[x][k];
		}
		sz2[x] += sz2[e[i]];
	}
	if(!e.size()){
		dp[x][1] = dp3[x][1] = 1;
	}
	//cout << dp[x][1] << ' ' << dp3[x][2] << ' ' << x << ' ' << e.size() << '\n';
}

void Solve(){
	cin >> n;
	for(int i = 1; i <= n; ++i){
		g[i].clear();
		sz[i] = sz2[i] = 0;
		for(int j = 0; j <= n; ++j){
			gg[i][j] = dp[i][j] = dp2[i][j] = dp3[i][j] = 0;
		}
	}
	for(int i = 1; i < n; ++i){
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	ans = 0;
	dfs(1, 0);
	cout << ans << '\n';
}

int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	inv[1] = 1;
	for(int i = 2; i <= 5000; i++)inv[i] = 1ll * inv[mod % i] * (mod - mod / i) % mod;
	int opt, T;
	cin >> opt >> T;
	for(; T--; Solve());
	return 0;
}
