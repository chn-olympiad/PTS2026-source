#include <iostream>
#include <cstdio>
#include <cstring>
#include <stdlib.h>
#include <algorithm>
#include <vector>
#define int long long
#define N 5005
#define clr(f,n) memset(f,0,sizeof(int) * (n))
#define cpy(f,g,n) memcpy(f,g,sizeof(int) * (n))
using namespace std;
const int mod = 998244353;
int qpow(int a,int b = mod - 2) {
	int res = 1;
	while(b) {
		if (b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}
const int G = 3,invg = qpow(G);
int tr[N << 1],tf;
void tpre(int n) {
	if (tf == n) return;
	tf = n;
	for (int i = 0;i < n;i ++)
		tr[i] = (tr[i >> 1] >> 1) | (i & 1 ? (n >> 1) : 0);
}
void ntt(int *f,int n,bool flag) {
	tpre(n);
	for (int i = 0;i < n;i ++)
		if (i < tr[i]) swap(f[i],f[tr[i]]);
	static int w[N] = {1};
	for (int p = 2;p <= n;p <<= 1) {
		int rotate = qpow(flag ? G : invg,(mod - 1) / p),len = p >> 1;
		for (int i = 1;i < len;i ++) w[i] = w[i - 1] * rotate % mod;
		for (int st = 0;st < n;st += p)
			for (int i = st;i < st + len;i ++) {
				int tt = f[i + len] * w[i - st] % mod;
				f[i + len] = f[i] - tt;
				if (f[i + len] < 0) f[i + len] += mod;
				f[i] = (f[i] + tt) % mod;
			}
	}
	if (!flag) {
		int invn = qpow(n);
		for (int i = 0;i < n;i ++) f[i] = f[i] * invn % mod;
	}
}
void px(int *f,int *g,int n) {
	for (int i = 0;i < n;i ++) f[i] = f[i] * g[i] % mod;
}
void mul(int *f,int *g,int m,int lim) {
	int n = 1;
	for (;n < m + m;n <<= 1);
	static int sav[N];
	cpy(sav,g,n),ntt(sav,n,1),ntt(f,n,1),px(f,sav,n),ntt(f,n,0);
	clr(f + lim,n - lim);
}
vector<int> g[N];
int c,T,n,p[N],g2[N];
void dfs(int cur,int fa) {
	g2[cur] = 1;
	int sum = 0;
	for (auto i : g[cur])
		if (i != fa) {
			dfs(i,cur);
			sum = (sum + g2[i]) % mod;
		}
	for (auto i : g[cur])
		if (i != fa) {
			p[i] = g2[i] * qpow(sum) % mod;
			g2[cur] = (g2[cur] + g2[i] * p[i] % mod) % mod;
		}
//	if (g[cur].size() != 1) {
//		for (auto i : g[cur])
//			if (i != fa) {
//				ls[0] = p[i],ls[1] = (mod - p[i]);
//	//			cout << cur << ' ' << i << ' ' << ls[0] << ' ' << ls[1] << '\n';
//				mul(f[i],ls,g[i].size(),g[i].size() + 2);
//				for (int j = 0;j < g[i].size();j ++) f[cur][j] = (f[cur][j] + f[i][j]) % mod;
//			}
//	}
}
signed main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
//	cout << 8 * qpow(3) % mod;
	cin >> c >> T;
	for (;T--;) {
		for (int i = 1;i <= n;i ++) g[i].clear();
		scanf("%lld",&n);
		bool flag = 1;
		for (int i = 1;i < n;i ++) {
			int u,v;
			scanf("%lld%lld",&u,&v);
			g[u].push_back(v);
			g[v].push_back(u);
			flag &= (u == i && v == i + 1);
		}
		if (flag) {
			puts("0");
			continue;
		}
		dfs(1,0);
//		for (int i = 1;i <= n;i ++) cout << g2[i] << ' ' << p[i] << '\n';
//		int ans = 0;
//		for (int i = 0;i < n + 1;i ++) ans = (ans + f[1][i] * i % mod) % mod;
		printf("%lld\n",g2[1]);
	}
	return 0;
}
