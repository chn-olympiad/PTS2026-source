#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod = 998244353;
const int mxn = 5010;
int Sub, n, k, ans, hd[mxn], e[mxn << 1][2], siz[mxn], a[mxn], inv[mxn << 1];
int f[mxn][mxn], b[mxn], c[mxn];
inline void add(int &x,int y){x+=y;if(x>=mod)x-=mod;}
inline int qmd(int x,int y){return x<mod?x:x-mod;}
int qpw(int x,int y=mod-2){int res=1;while(y>0){if(y&1)res=(ll)res*x%mod;x=(ll)x*x%mod;y>>=1;}return res;}
void dfs(int u, int fa){
	siz[u] = 1;
	int i, j, p, v, x, y, t, l, r, inv0;
	for(i = hd[u]; i > 0; i = e[i][0]){
		v = e[i][1];
		if(v != fa){
			dfs(v, u);
			siz[u] += siz[v];
		}
	}
	k = 0;
	for(i = hd[u]; i > 0; i = e[i][0]){
		v = e[i][1];
		if(v != fa){
			a[++k] = v;
		}
	}
	memset(f[u], 0, sizeof(int) * (siz[u] + 1));
	if(!k){
		f[u][0] = 1;
		return;
	}
	c[0] = 1;
	for(i = 1, x = 0; i <= k; i++){
		v = a[i]; y = siz[v];
		memcpy(b, c, sizeof(int) * (x + 1));
		memset(c, 0, sizeof(int) * (x + y + 1));
		for(j = 0; j <= x; j++){
			for(p = 0; p <= y; p++){
				add(c[j + p], (ll)b[j] * f[v][p] % mod);
			}
		}
		x += y;
	}
//	for(i = 0; i <= siz[u] - 1; i++){
//		printf("c %d %d %d\n", u, i, c[i]);
//	}
	for(i = 1; i <= k; i++){
		v = a[i]; x = siz[v]; y = siz[u] - siz[v] - 1;
		r = 0;
		l = 0;
		while(l <= x && !f[v][l]) l++;
//		assert(l <= x);//
		inv0 = qpw(f[v][l]);
		for(j = 0; j <= y; j++){
			b[j] = c[j + l];
			for(p = max(j + l - x, 0); p < j; p++){
				add(b[j], mod - (ll)b[p] * f[v][j + l - p] % mod);
			}
			b[j] = (ll)b[j] * inv0 % mod;
		}
		for(j = 0; j <= x; j++){
			for(p = 0, t = 0; p <= y; p++){
				t = (t + (ll)b[p] * inv[j + p + k]) % mod;
			}
			t = t * (j + 1ll) % mod * f[v][j] % mod;
			add(f[u][j + 1], t);
			add(r, t);
//			printf("b, t:  %d %d %d %d %d %d\n", u, i, v, j, b[j], t);
		}
		ans = (ans + (ll)r * (siz[u] - siz[v] - 1)) % mod;
	}
}
void solve(){
	ans = 0;
	int i, u, v;
	scanf("%d", &n);
	for(i = 1; i <= n; i++) hd[i] = 0;
	for(i = 1; i >> 1 < n - 1; i++){
		scanf("%d%d", &u, &v);
		e[i][0] = hd[u]; e[i][1] = v; hd[u] = i;
		i++;
		e[i][0] = hd[v]; e[i][1] = u; hd[v] = i;
	}
	for(i = 2, inv[0] = 0, inv[1] = 1; i <= n << 1; i++) inv[i] = (ll)(mod - mod / i) * inv[mod % i] % mod;
	dfs(1, 0);
	printf("%d\n", ans);
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int t = 1;
	scanf("%d%d", &Sub, &t);
	while(t--) solve();
	return 0;
}
