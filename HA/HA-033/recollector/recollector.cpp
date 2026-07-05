#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 5e3 + 10, mod = 998244353;
int n, Ans, inv[N], sz[N], Sz[N], mxd[N], h[N], f[N][N], g[N][N];
vector<int> ed[N];

ll qpow(ll x, int y){
	ll res = 1;
	while(y){
		if(y & 1) res = res * x % mod;
		x = x * x % mod, y >>= 1;
	}
	return res;
}

void pre(){
	for(int i = 1; i < N; ++i) inv[i] = qpow(i, mod - 2);
	return;
}

void dfs(int x, int fa){
	Sz[x] = 1;
	if(ed[x].size() == 1 && x != 1){
		sz[x] = f[x][1] = mxd[x] = 1, Ans += 1;
		return;
	}
	for(auto y : ed[x]){
		if(y == fa) continue;
		dfs(y, x), mxd[x] = max(mxd[x], mxd[y] + 1), Sz[x] += Sz[y];
	}
	for(int i = 1; i <= n; ++i) g[0][i] = 0;
	g[0][0] = 1;
	for(auto y : ed[x]){
		if(y == fa) continue;
		for(int i = 0; i <= sz[x]; ++i) g[y][i] = g[0][i];
		for(auto ty : ed[x]){
			if(ty == fa) continue;
			if(ty == y) break;
			for(int i = 0; i <= sz[x]; ++i) h[i] = g[ty][i], g[ty][i] = 0;
			for(int i = 0; i <= sz[x] - mxd[ty]; ++i)
				for(int j = 1; j <= mxd[y]; ++j)
					g[ty][i + j] = (g[ty][i + j] + 1LL * h[i] * f[y][j] % mod) % mod;
			for(int i = 0; i <= sz[x]; ++i) h[i] = 0;
		}
		for(int i = 0; i <= sz[x]; ++i) h[i] = g[0][i], g[0][i] = 0;
		for(int i = 0; i <= sz[x]; ++i)
			for(int j = 1; j <= mxd[y]; ++j)
				g[0][i + j] = (g[0][i + j] + 1LL * h[i] * f[y][j] % mod) % mod;
		for(int i = 0; i <= sz[x]; ++i) h[i] = 0;
		sz[x] += mxd[y];
	}
	for(auto y : ed[x]){
		if(y == fa) continue;
		for(int i = 0; i <= sz[x] - mxd[y]; ++i)
			for(int j = 1; j <= mxd[y]; ++j){
				f[x][j + 1] = (f[x][j + 1] + 1LL * g[y][i] * f[y][j] % mod * j % mod * inv[i + j] % mod) % mod;
				Ans = (Ans - 1LL * g[y][i] * f[y][j] % mod * j % mod * inv[i + j] % mod * Sz[y] % mod) % mod;
			}
	}
	if(x != 1) Ans = (Ans + Sz[x]) % mod;
	return;
}

void mian(){
	scanf("%d", &n);
	for(int i = 1, x, y; i < n; ++i){
		scanf("%d%d", &x, &y);
		ed[x].push_back(y), ed[y].push_back(x);
	}
	dfs(1, 0);
	printf("%d\n", (Ans + mod) % mod), Ans = 0;
	for(int i = 1; i <= n; ++i){
		ed[i].clear(), sz[i] = mxd[i] = Sz[i] = 0;
		for(int j = 1; j <= n; ++j) f[i][j] = g[i][j] = 0;
	}
	return;
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int id, T = 1;
	cin >> id >> T;
	pre();
	for(; T; --T) mian();
	return 0;
}
