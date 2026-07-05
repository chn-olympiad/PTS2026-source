#include<bits/stdc++.h>
using namespace std;
const int N=5050, M=1<<13|9, mod=998244353, B=5;
int T, n, m, i, j, k, x, y, r[N], l, v[N], h[N], omg[M], inv[M], len, ans;
struct B{
	int l, r, q;
} d[N*2];
void cun(int a, int b) {
	d[++l].l = a, d[l].r = b, d[l].q = r[a], r[a] = l;
}
int cf(int a, int b) {
	if (!b) return 1;
	if (b&1) return 1ll*a*cf(a, b-1)%mod;
	return cf(1ll*a*a%mod, b/2);
}
void init(int n) {
	int i, s=cf(3, (mod-1)/n);
	for (omg[0]=i=1; i<n; i++) omg[i] = 1ll*omg[i-1]*s%mod;
	inv[n-1] = cf(omg[n-1], mod-2);
	for (i=n-1; i; i--) inv[i-1] = 1ll*inv[i]*s%mod;
}
void ntt(int *a, int n, int *omg) {
	int i, j, k, m, lim = -1, t;
	k = n;
	while (k) k >>= 1, lim++;
	for (i=0; i<n; i++) {
		for (t=j=0; j<lim; j++) {
			if (i>>j&1) t |= 1<<lim-j-1;
		}
		if (i < t) swap(a[i], a[t]);
	}
	for (i=2; i<=n; i*=2) {
		m = i>>1;
		for (int *p=a; p!=a+n; p+=i) {
			for (j=0; j<m; j++) {
				t = 1ll*omg[n/i*j]*p[j+m]%mod;
				p[j+m] = (p[j]-t+mod)%mod, p[j] = (p[j]+t)%mod;
			}
		}
	}
}
int p[N][N], f[N][M], f2[N][M], go[N], to[N], mh[N], c[N][M], c2[N][M], t, now[M], lenc, ni[M*2];
void in_dfs(int k, int last) {
	int i, y;
	v[k] = h[k] = 1;
	for (i=r[k]; i; i=d[i].q) {
		y = d[i].r;
		if (y == last) continue;
		in_dfs(y, k);
		v[k] += v[y];//v:子树大小 
		h[k] = max(h[k], h[y]+1);//h:子树高 
	}
}
void out(int k) {
	if (k == 0) {
		printf("0   ");
		return;
	}
	for (int i=1; i<=100; i++) {
		for (int j=1; j<=100; j++) {
			if (k == 1ll*i*cf(j, mod-2)%mod) {
				printf("%d/%d ", i, j);
				return;
			}
		}
	}
	printf("-1  ");
}
void in(int k, int *a, int t) {
	while (k<=t) {
		for (int i=0; i<len; i++) c[k][i] = 1ll*c[k][i]*a[i]%mod;
		k += -k&k;
	}
}
void in2(int k, int *a, int t) {
	while (k<=t) {
		for (int i=0; i<len; i++) c2[k][i] = 1ll*c2[k][i]*a[i]%mod;
		k += -k&k;
	}
}
void chu(int k, int *a, int t) {
	while (k) {
		for (int i=0; i<len; i++) a[i] = 1ll*a[i]*c[k][i]%mod;
		k -= -k&k;
	}
}
void chu2(int k, int *a, int t) {
	while (k) {
		for (int i=0; i<len; i++) a[i] = 1ll*a[i]*c2[k][i]%mod;
		k -= -k&k;
	}
}
void dfs(int k, int last) {
	int i, j, y, u, flag=0, t=0;
	for (i=r[k]; i; i=d[i].q) {
		y = d[i].r;
		if (y == last) continue;
		flag = 1, dfs(y, k);
	}
	if (!flag) {
		p[k][1] = 1;
		return;
	}
	len = 1;
	while (len <= v[k]) len <<= 1;
	init(len), lenc = cf(len, mod-2);
	for (i=r[k]; i; i=d[i].q) {
		y = d[i].r;
		if (y == last) continue;
		t++, mh[t] = h[y], go[t] = v[y], to[t] = y;
		for (j=1; j<=h[y]; j++) f[t][j] = f2[t][j] = p[y][j];//f记录了每个儿子的每个重链长度概率 
		ntt(f[t], len, omg);
	}
	for (i=1; i<=t; i++) {
		for (j=0; j<len; j++) c[i][j] = c2[i][j] = 1;
	}
	for (i=1; i<=t; i++) in(i, f[i], t), in2(t+1-i, f[i], t);
	for (i=1; i<=t; i++) {//求每条边重边概率 
		for (j=0; j<len; j++) now[j] = 1;
		chu(i-1, now, t), chu2(t-i, now, t);
		ntt(now, len, inv);
		for (j=0; j<len; j++) now[j] = 1ll*now[j]*lenc%mod;
		int sum = 0;
		for (j=1; j<=mh[i]; j++) {//单条是f[i][j]，其余是now[u] 
			int jl;
			for (u=0; u<len; u++) {
				jl = 1ll*f2[i][j]*now[u]%mod*j%mod*ni[u+j]%mod, p[k][j+1] = (p[k][j+1]+jl)%mod, sum = (sum+jl)%mod;
			}
		}
		ans = (ans+1ll*(1-sum+mod)*go[i])%mod;
	}
	for (i=1; i<=t; i++) {
		for (j=0; j<len; j++) f[i][j] = f2[i][j] = 0;
	}
} 
int main() {//记住要算的是轻边期望不是重边期望！！！
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%*d%d", &T);
	for (i=1; i<M*2; i++) ni[i] = cf(i, mod-2); 
	while (T--) {
		ans = 0;
		memset(p, 0, sizeof(p));
		scanf("%d", &n);
		for (l=0, i=1; i<=n; i++) r[i] = 0;
		for (i=1; i<n; i++) scanf("%d%d", &x, &y), cun(x, y), cun(y, x);
		in_dfs(1, 0);
		dfs(1, 0);
		printf("%d\n", ans);
	}
	return 0;
}
