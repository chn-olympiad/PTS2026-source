#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using PO = vector<int>;
const int MAXN = 5005;
const int MOD = 998244353;
int T,n;
vector<int> tmp[MAXN],G[MAXN];
PO dp[MAXN];
int sz[MAXN];
int ans = 0;
int fac[MAXN * MAXN],invfac[MAXN * MAXN],inv[MAXN * MAXN];

void init(int x,int fa){
	sz[x] = 1;
	for (auto y : tmp[x]){
		if (y == fa)continue;
		G[x].push_back(y);
		init(y,x);
		sz[x] += sz[y];
	}	
}

inline void add_eq(int &x,int d){
	x += d;
	if (x >= MOD)x -= MOD;
}
inline int add(int x,int y){add_eq(x,y); return x;}
inline void sub_eq(int &x,int d){add_eq(x,MOD - d);}
inline int sub(int x,int y){return add(x,MOD - y);}

int qpow(int a,int b){
	int ans = 1;
	while (b){
		if (b & 1)ans = (ll)ans * a % MOD;
		b >>= 1;
		a = (ll)a * a % MOD;
	}
	return ans;
}

PO operator + (PO a,PO b){
	size_t sz = max(a.size(),b.size());
	a.resize(sz),b.resize(sz);
	for (size_t i = 0;i < a.size();i ++)
		add_eq(a[i],b[i]);
	return a;
}

PO operator * (PO a,PO b){
	PO ans(a.size() + b.size() - 1);
	for (size_t i = 0;i < a.size();i ++)
		for (size_t j = 0;j < b.size();j ++)
			add_eq(ans[i + j],(ll)a[i] * b[j] % MOD);
	return ans;
}

PO operator / (PO a,PO b){
	// printf("a:");
	// for (auto it : a)printf(" %d",it);
	// printf("\nb:");
	// for (auto it : b)printf(" %d",it);
	// printf("\n");
	size_t lena = a.size() - 1,lenb = b.size() - 1;
	int inv = qpow(b.back(),MOD - 2);
	size_t len = lena - lenb;
	PO ans(len + 1);
	for (size_t i = lena;i >= lenb;i --){
		int val = (ll)a[i] * inv % MOD;
		ans[i - lenb] = val;
		for (size_t j = 0;j <= lenb;j ++)sub_eq(a[i - j],(ll)val * b[lenb - j] % MOD);
	}
	// printf("ans:");
	// for (auto it : ans)printf(" %d",it);
	// printf("\n");
	return ans;
}

void print(PO p){
	for (auto it : p)printf("%d ",it);
	printf("\n");
}

void dfs(int x){
	if (G[x].empty()){
		dp[x].push_back(0);
		dp[x].push_back(1);
		return;
	}
	int maxdep = 0;
	PO g[2];
	g[0] = {1};
	for (size_t j = 0;j < G[x].size();j ++){
		int y = G[x][j];
		dfs(y);
		PO w(dp[y].size());
		for (size_t i = 0;i < dp[y].size();i ++){
			w[i] = (ll)dp[y][i] * i % MOD * (sz[x] - sz[y] - 1) % MOD;
			// printf("w %d = %d (%d %d)\n",i,w[i],dp[y][i],(sz[x] - sz[y] - 1));
		}
		// print(g[1]),print(dp[y]),print(g[0]),print(w);
		g[1] = g[1] * dp[y] + g[0] * w,g[0] = g[0] * dp[y];
		
		maxdep = max(maxdep,(int)dp[y].size());
	}
	for (size_t i = 0;i < g[1].size();i ++){
		add_eq(ans,(ll)g[1][i] * inv[i] % MOD);
		// printf("g %lu = %d\n",i,g[1][i]);
	}
	// printf("ans %d = %d\n",x,ans);

	dp[x].resize(maxdep + 1);

	for (size_t j = 0;j < G[x].size();j ++){
		int y = G[x][j];
		PO f = g[0] / dp[y];
		// printf("f %d %d:",x,j);
		// for (auto it : f)printf(" %d",it);
		// printf("\n");

		for (size_t i = 0;i < dp[y].size();i ++)
			for (size_t k = 0;k < f.size();k ++){
				// printf("%lu %d %lu %d\n",i,dp[y][i],k,f[k]);
				add_eq(dp[x][i + 1],(ll)dp[y][i] * f[k] % MOD * i % MOD * inv[i + k] % MOD);
			}
	}
	// for (int i = 0;i < (int)dp[x].size();i ++)printf("dp %d %d = %d\n",x,i,dp[x][i]);
}

int main(){
	#ifndef kevin
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	#endif
	fac[0] = 1;
	for (int i = 1;i < MAXN * MAXN;i ++)fac[i] = (ll)fac[i - 1] * i % MOD;
	invfac[MAXN * MAXN - 1] = qpow(fac[MAXN * MAXN - 1],MOD - 2);
	for (int i = MAXN * MAXN - 2;i >= 0;i --)invfac[i] = (ll)invfac[i + 1] * (i + 1) % MOD;
	for (int i = 1;i < MAXN * MAXN;i ++)
		inv[i] = (ll)fac[i - 1] * invfac[i] % MOD;
	scanf("%*d%d",&T);
	while (T --){
		scanf("%d",&n);
		for (int i = 1;i < n;i ++){
			int x,y;
			scanf("%d%d",&x,&y);
			tmp[x].push_back(y);
			tmp[y].push_back(x);
		}
		init(1,0);
		dfs(1);
		printf("%d\n",ans);

		for (int i = 1;i <= n;i ++){
			tmp[i].clear();
			G[i].clear();
			dp[i].clear();
			dp[i].shrink_to_fit();
			ans = 0;
		}
	}
	return 0;
}