#include<bits/stdc++.h>
#define lowbit(x) x & (-x)
#define fi first
#define se second
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int N = 5050, mod = 998244353;
inline ll read(){
	ll x = 0, f = 1;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')
		  f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		x = (x << 1) + (x << 3) + (c ^ 48);
		c = getchar();
	}
	return x * f;
}
inline void write(ll x){
	if(x < 0){
		putchar('-');
		x = -x;
	}
	if(x > 9)
	  write(x / 10);
	putchar(x % 10 + '0');
}
int c, T, n, ans;
int siz[N], inv[N], mxdep[N];
int dp[N][N], f[N][N], g[N][N], h[N];
vector<int> E[N];
inline void add(int u, int v){
	E[u].push_back(v);
	E[v].push_back(u);
}
inline void init(){
	inv[0] = inv[1] = 1;
	for(int i = 2; i < N; ++i)
	  inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
//	cerr << "get: " << (1ll * inv[21] * 8 % mod + 1ll * inv[35] * 3 % mod + 1ll * inv[49] * 4 % mod) % mod << '\n';
}
inline void dfs(int u, int fa){
	siz[u] = 1;
	vector<int> V;
	int son = 0;
	for(auto v : E[u]){
		if(v == fa)
		  continue;
		++son;
		dfs(v, u);
		siz[u] += siz[v];
		mxdep[u] = max(mxdep[v] + 1, mxdep[u]);
		V.push_back(v);
	}
	if(!son){
		dp[u][1] = 1;
		mxdep[u] = 1;
		return ;
	}
	for(int i = 0; i <= mxdep[u]; ++i)
	  dp[u][i] = 0;
	int sum = 0;
	for(int i = 0; i < son; ++i){
		int v = V[i];
		if(!i){
			for(int j = 0; j <= mxdep[v]; ++j)
			  f[i][j] = dp[v][j];
		}
		else{
			for(int j = 0; j <= mxdep[v] + sum; ++j)
			  f[i][j] = 0;
			for(int j = 1; j <= mxdep[v]; ++j)
			  for(int k = 1; k <= sum; ++k)
			    f[i][j + k] = (f[i][j + k] + 1ll * f[i - 1][k] * dp[v][j] % mod) % mod;
		}
//		if(mxdep[v] > siz[v]){
//			cerr << v << ' ' << mxdep[v] << ' ' << siz[v] << '\n';
//			assert(mxdep[v] <= siz[v]);
//		}
		sum += mxdep[v];
	}
	sum = 0;
	for(int i = son - 1; i >= 0; --i){
		int v = V[i];
		if(i == son - 1){
			for(int j = 0; j <= mxdep[v]; ++j)
			  g[i][j] = dp[v][j];			
		}
		else{
			for(int j = 0; j <= mxdep[v] + sum; ++j)
			  g[i][j] = 0;
			for(int j = 1; j <= mxdep[v]; ++j)
			  for(int k = 1; k <= sum; ++k)
			    g[i][j + k] = (g[i][j + k] + 1ll * g[i + 1][k] * dp[v][j] % mod) % mod;
		}
		sum += mxdep[v];
	}
	g[son][0] = 1;
	int num = 0;
	for(int i = 0; i < son; ++i){
		int v = V[i];
		int p = 0;
		if(!i){
			for(int j = 1; j <= mxdep[v]; ++j){
				for(int k = 0; k <= sum - mxdep[v]; ++k){
					dp[u][j + 1] = (dp[u][j + 1] + 1ll * dp[v][j] * g[i + 1][k] % mod * inv[k + j] % mod * j % mod) % mod;
//					if(u == 13 && v == 7 && dp[v][j] && g[i + 1][k])
//					  cerr << dp[v][j] << '*' << g[i + 1][k] << '*' << k << '/' << k + j << '\n';
					p = (p + 1ll * dp[v][j] * g[i + 1][k] % mod * inv[k + j] % mod * k % mod) % mod;
				}
			}
		}
		else if(i == son - 1){
			for(int j = 1; j <= mxdep[v]; ++j){
				for(int k = 0; k <= sum - mxdep[v]; ++k){
					dp[u][j + 1] = (dp[u][j + 1] + 1ll * dp[v][j] * (i == 0 ? 1 : f[i - 1][k]) % mod * inv[k + j] % mod * j % mod) % mod;
					p = (p + 1ll * dp[v][j] * (i == 0 ? 1 : f[i - 1][k]) % mod * inv[k + j] % mod * k % mod) % mod;
				}
			}
		}
		else{
			for(int j = 1; j <= sum; ++j)
			  h[j] = 0;
			for(int j = 1; j <= num; ++j)
			  for(int k = 1; k <= sum - num - mxdep[v]; ++k)
			    h[j + k] = (h[j + k] + 1ll * f[i - 1][j] * g[i + 1][k] % mod) % mod;
			for(int j = 1; j <= mxdep[v]; ++j){
				for(int k = 1; k <= sum - mxdep[v]; ++k){
					dp[u][j + 1] = (dp[u][j + 1] + 1ll * dp[v][j] * h[k] % mod * inv[k + j] % mod * j % mod) % mod;
					p = (p + 1ll * dp[v][j] * h[k] % mod * inv[k + j] % mod * k % mod) % mod;
				}
			}
		}
//		cerr << "edge: " << u << ' ' << v << ' ' << p << '\n';
		ans = (ans + 1ll * p * siz[v] % mod) % mod;
		num += mxdep[v];
	}
//	cerr << "node: " << u << '\n';
//	cerr << "   ";
//	for(int i = 1; i <= mxdep[u]; ++i){
//		cerr << dp[u][i] << ' ';
//	}
//	cerr << '\n';
}
inline void solve(){
	ans = 0;
	n = read();
	for(int i = 1; i <= n; ++i){
		E[i].clear();
		mxdep[i] = 0;
	}
	for(int u, v, i = 1; i < n; ++i){
		u = read(), v = read();
		add(u, v);
	}
//	if(T == 4)
//	  return ;
	dfs(1, 1);
	write(ans);
	putchar('\n');
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	init();
	c = read(), T = read();
	while(T--)
	  solve();
	return 0;
}