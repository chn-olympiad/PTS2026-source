#include<bits/stdc++.h>
#define int long long
using namespace std;
char buf[1<<20],*p1,*p2;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf,1,1<<20,stdin),p1 == p2) ? 0 : *p1++)
template <typename T>
inline void read(T& x){
	x = 0;
	int f = 1;
	char ch = gc();
	while(!isdigit(ch)){
		if(ch == '-') f = -1;
		ch = gc();
	}
	while(isdigit(ch)){
		x = (x << 1) + (x << 3) + ch - '0';
		ch = gc();
	}
	x *= f;
}
const int MOD = 998244353;
int qpow(int a,int b){
	int res = 1;
	for( ; b; b >>= 1){
		if(b & 1) res = (res * a) % MOD;
		a = (a * a) % MOD;
	}
	return res;
}
int c,T,n;
struct edge{
	int to,nxt;
}e[10010];
int nE = 1,hd[5010];
void add(int u,int v){
	e[++nE] = (edge){v,hd[u]};
	hd[u] = nE;
}
int inv[5010],f[5010][5010],sz[5010],g[5010],tmp[5010],gg[5010],ans = 0;
void dfs(int u,int fa){
	for(int i = hd[u]; i; i = e[i].nxt){
		int v = e[i].to;
		if(v == fa) continue;
		dfs(v,u);
	}
	memset(g,0,sizeof(g)),memset(f[u],0,sizeof(f[u]));
	g[0] = 1;
	sz[u] = 0;
	for(int i = hd[u]; i; i = e[i].nxt){
		int v = e[i].to;
		if(v == fa) continue;
		for(int j = 0; j <= sz[u]; j++) tmp[j] = g[j],g[j] = 0;
		for(int j = 0; j <= sz[u]; j++){
			for(int k = 1; k <= sz[v]; k++){
				(g[j + k] += tmp[j] * f[v][k]) %= MOD;
			}
		}
		sz[u] += sz[v];
	}
	sz[u]++;
//	printf("! %lld\n",u);
//	for(int i = 0; i <= sz[u]; i++) printf("%lld ",g[i]);
//	printf("\n");
	if(sz[u] == 1){
		f[u][1] = 1;
		return;
	}
	(ans += sz[u] - 1) %= MOD;
	for(int i = hd[u]; i; i = e[i].nxt){
		int v = e[i].to;
		if(v == fa) continue;
		int mxid = sz[v];
		while(!f[v][mxid]) mxid--;
		int coef = qpow(f[v][mxid],MOD - 2);
		for(int j = sz[u]; j >= 0; j--) gg[j] = g[j];
		for(int j = sz[u] - sz[v]; j >= 0; j--){
			tmp[j] = gg[j + mxid] * coef % MOD;
			for(int k = 1; k <= sz[v]; k++) (gg[j + k] -= tmp[j] * f[v][k]) %= MOD;
		}
		for(int j = 0; j <= sz[u] - sz[v]; j++){
			for(int k = 1; k <= sz[v]; k++){
				(f[u][k + 1] += f[v][k] * k % MOD * inv[k + j] % MOD * tmp[j]) %= MOD;
				(ans -= sz[v] * k % MOD * f[v][k] % MOD * inv[k + j] % MOD * tmp[j]) %= MOD;
			}
		}
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1] = 1;
	for(int i = 2; i <= 5005; i++) inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;
	read(c),read(T);
	while(T--){
		read(n);
		nE = 1;
		for(int i = 1; i <= n; i++) hd[i] = 0;
		for(int i = 1,u,v; i < n; i++){
			read(u),read(v);
			add(u,v),add(v,u);
		}
		ans = 0;
		dfs(1,0);
		printf("%lld\n",(ans + MOD) % MOD);
	}
	return 0;
}
