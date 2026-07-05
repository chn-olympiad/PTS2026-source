#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define fi first
#define se second
#define pii pair<int, int>
using namespace std;

const int maxn = 1505;
const int mod = 998244353;
int n, dp[maxn][maxn], f[2][maxn][maxn], g[2][maxn][2], mx[maxn], siz[maxn], inv[maxn];
vector<int> E[maxn]; 
int ans, s;

void Add(int &x, int y){((x += y) >= mod) && (x -= mod);}

void dfs(int u, int fa){
	siz[u] = 1;
	for(int v : E[u]) if(v ^ fa) dfs(v, u), siz[u] += siz[v], Add(s, siz[v]);
	int now = 0, s = 0;
//	memset(f[0], 0, sizeof(f[0]));
//	memset(g[0], 0, sizeof(g[0]));
	f[0][0][0] = 1;
	g[0][0][0] = 1;
	for(int v : E[u]) if(v ^ fa){
		now ^= 1;
		for(int j = 0; j <= s + mx[v]; j++){
			for(int i = 0; i <= max(mx[u], mx[v]); i++) f[now][i][j] = 0;
			for(int o : {0, 1}) g[now][j][o] = 0;
		}
//		memset(f[now], 0, sizeof(f[now]));
//		memset(g[now], 0, sizeof(g[now]));
		for(int i = 0; i <= mx[u]; i++){
			for(int j = 0; j <= s; j++){
				for(int k = 1; k <= mx[v]; k++){
					Add(f[now][i][j + k], 1ll * f[now ^ 1][i][j] * dp[v][k] % mod);
				}
			}
		}
		for(int j = 0; j <= s; j++)	for(int k = 1; k <= mx[v]; k++){
			for(int o : {0, 1}) Add(g[now][j + k][o], 1ll * g[now ^ 1][j][o] * dp[v][k] % mod);
		}
		for(int j = 0; j <= s; j++) for(int k = 1; k <= mx[v]; k++){
			Add(f[now][k][j + k], 1ll * f[now ^ 1][0][j] * dp[v][k] % mod); 
			Add(g[now][j + k][1], 1ll * g[now ^ 1][j][0] * dp[v][k] % mod * siz[v] % mod * k % mod); 
		}
		s += mx[v]; mx[u] = max(mx[u], mx[v]);
	}
	if(mx[u] == 0){
		mx[u] = 1; dp[u][1] = 1;
	}else{
		mx[u]++;
		for(int i = 1; i < mx[u]; i++){
			for(int j = 0; j <= s; j++){
				Add(dp[u][i + 1], 1ll * inv[j] * i % mod * f[now][i][j] % mod);
			}
		}
		for(int j = 0; j <= s; j++){
			Add(ans, 1ll * g[now][j][1] * inv[j] % mod);
		}
	}
	for(int j = 0; j <= mx[u]; j++) for(int k = 0; k <= s; k++) f[0][j][k] = f[1][j][k] = 0;
	for(int j = 0; j <= s; j++) for(int o : {0, 1}) g[0][j][o] = g[1][j][o] = 0;
//	cout << u << ":\n";
//	for(int i = 1; i <= mx[u]; i++){
//		cout << dp[u][i] << ' ';
//	}
//	cout << '\n';	
}

void solve(){
	cin >> n;
	inv[1] = inv[0] = 1; for(int i = 2; i <= n; i++) inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
	for(int i = 1; i < n; i++){
		int u, v; cin >> u >> v; E[u].pb(v); E[v].pb(u);
	}
	ans = 0; s = 0;
	dfs(1, 0);
	for(int i = 1; i <= n; i++){
		E[i].clear();
		for(int j = 1; j <= mx[i]; j++) dp[i][j] = 0;
		mx[i] = 0;
	}
	cout << (s - ans + mod) % mod << '\n';
}

signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	int c, t; cin >> c >> t; while(t--) solve();
	
	return 0;
}
