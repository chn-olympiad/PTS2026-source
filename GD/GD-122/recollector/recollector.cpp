#include<bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int s = 0, f = 1;char ch = getchar();
	while(!isdigit(ch)){if(ch == '-')f = -1;ch = getchar();}
	while(isdigit(ch)){s = s * 10 + ch - '0';ch = getchar();}
	return s * f;
}
const int MAXN = 5e3 + 5, MOD = 998244353;
int c, t, n, p[MAXN], ans[MAXN], siz[MAXN], f[MAXN][MAXN], g[2][MAXN];
vector <int> vc[MAXN];
int fpow(int a, int b){
	int res = 1;
	while(b){
		if(b & 1ll)res = res * a % MOD;
		a = a * a % MOD;
		b >>= 1ll;
	}
	return res;
}
void dfs(int x, int fa){
	siz[x] = 1;
	for(int v : vc[x]){
		if(v == fa)continue;
		dfs(v, x);
		siz[x] += siz[v];
	}
	if(siz[x] == 1){
		f[x][1] = 1;
		return ;
	}
	for(int v : vc[x]){
		if(v == fa)continue;
		for(int i = 0;i <= siz[x];i ++)g[0][i] = g[1][i] = 0;
		g[0][0] = 1;
		int op = 0;
		for(int v2 : vc[x]){
			if(v2 == v || v2 == fa)continue;
			op ^= 1;
			for(int i = 0;i <= siz[x];i ++){
				if(g[op ^ 1][i] == 0)continue;
				for(int j = 1;j <= siz[v2] && ((i + j) <= siz[x]);j ++)
					g[op][i + j] = (g[op][i + j] + g[op ^ 1][i] * f[v2][j] % MOD) % MOD;
			}
		}
		for(int j = 0;j <= siz[x];j ++){
			if(g[op][j] == 0)continue;
			for(int i = 1;i <= siz[v];i ++){
				int h = i * fpow(i + j, MOD - 2) % MOD * g[op][j] % MOD * f[v][i] % MOD;
				p[v] = (p[v] + h) % MOD;
				f[x][i + 1] = (f[x][i + 1] + h) % MOD;
			}
		}
	}
}
void dfs2(int x, int fa){
	if(x == 1)
		ans[x] = 0;
	else ans[x] = (ans[fa] + (1 + MOD - p[x]) % MOD) % MOD;
	for(int v : vc[x]){
		if(v == fa)continue;
		dfs2(v, x);
	}
}
signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	c = read(), t = read();
	while(t --){
		memset(f, 0, sizeof(f));
		memset(p, 0, sizeof(p));
		memset(ans, 0, sizeof(ans));
		memset(siz, 0, sizeof(siz));
		for(int i = 1;i <= n;i ++)vc[i].clear();
		n = read();
		for(int i = 1;i < n;i ++){
			int u = read(), v = read();
			vc[u].push_back(v);
			vc[v].push_back(u);
		}
		dfs(1, 0);
		dfs2(1, 0);
		int ct = 0;
		for(int i = 1;i <= n;i ++){
//			printf("%lld %lld %lld ", i, ans[i], p[i]);
//			if(i == 1)printf("0");
//			if(i == 2)printf("%lld", fpow(3, MOD - 2));
//			if(i == 3)printf("%lld", 2 * fpow(3, MOD - 2) % MOD);
//			if(i == 4)printf("%lld", 5 * fpow(6, MOD - 2) % MOD);
//			if(i == 5)printf("%lld", 5 * fpow(6, MOD - 2) % MOD);
//			puts("");
			ct = (ct + ans[i]) % MOD;
		}
		printf("%lld\n", ct);
	}
	return 0;
} 
