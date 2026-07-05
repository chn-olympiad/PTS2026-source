#include<bits/stdc++.h>
using namespace std;

const int MAXN = 5005, mod = 998244353;
int n, ans, inv[MAXN];
struct Edge{ int to, nxt; }e[MAXN << 1];
int head[MAXN], cur;
void Add(int u, int v){ e[++cur] = {v, head[u]}; head[u] = cur; }
int dp[MAXN][MAXN], siz[MAXN], f[MAXN][MAXN], tmp[MAXN];

void add(int &x, int y){ ((x += y) >= mod) && (x -= mod); }
int qpow(int a, int b){ int res = 1; for(; b; b >>= 1, a = 1ll * a * a % mod) if(b & 1) res = 1ll * res * a % mod; return res; }

void dfs(int u, int fa){
	siz[u] = 1;
	f[u][0] = 1, f[u][1] = 0;
	for(int i = head[u]; i; i = e[i].nxt){
		int v = e[i].to; if(v == fa) continue;
		dfs(v, u);
		for(int i = 0; i <= siz[u] + siz[v]; ++i) tmp[i] = 0;
		for(int i = 0; i <= siz[u]; ++i){
			for(int j = 0; j <= siz[v]; ++j){
				add(tmp[i + j], 1ll * f[u][i] * dp[v][j] % mod);
			}
		}
		siz[u] += siz[v];
		for(int i = 0; i <= siz[u]; ++i) f[u][i] = tmp[i];
	}
	for(int i = 0; i <= siz[u]; ++i) dp[u][i] = 0;
	if(siz[u] == 1){ dp[u][1] = 1; return; }
	int L = 0; while(!f[u][L]) L++;
	int R = siz[u]; while(!f[u][R]) R--;
	for(int i = head[u]; i; i = e[i].nxt){
		int v = e[i].to; if(v == fa) continue;
		for(int i = 0; i <= siz[u]; ++i) tmp[i] = f[u][i];
		int l = 0; while(!dp[v][l]) l++;
		int r = siz[v]; while(!dp[v][r]) r--;
		int x = qpow(dp[v][l], mod - 2);
		for(int i = L - l; i <= R - r; ++i){
			tmp[i] = 1ll * tmp[i + l] * x % mod;
			for(int j = l; j <= r; ++j){
				add(tmp[i + j], mod - 1ll * tmp[i] * dp[v][j] % mod);
			}
		}
		for(int i = L - l; i <= R - r; ++i){
			for(int j = 0; j <= siz[v]; ++j){
				add(dp[u][j + 1], 1ll * tmp[i] * dp[v][j] % mod * inv[j + i] % mod * j % mod);
				add(ans, 1ll * tmp[i] * dp[v][j] % mod * inv[j + i] % mod * j % mod * siz[v] % mod);
			}
		}
	}
}

void solve(){
	cin >> n; cur = ans = 0;
	for(int i = 1; i <= n; ++i) head[i] = 0;
	for(int i = 1, u, v; i < n; ++i) cin >> u >> v, Add(u, v), Add(v, u);
	inv[0] = inv[1] = 1; for(int i = 2; i <= n; ++i) inv[i] = 1ll * inv[mod % i] * (mod - mod / i) % mod;
	dfs(1, 0);
	int res = 0; for(int i = 1; i <= n; ++i) add(res, siz[i] - 1);
	cout << (res - ans + mod) % mod << '\n';
}

signed main(){
	freopen("recollector.in", "r", stdin), freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int _, T; cin >> _ >> T; while(T--) solve();
	
	return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5


0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
