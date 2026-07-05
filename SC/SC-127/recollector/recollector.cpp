#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x = 0,f = 1;
	char c = getchar();
	while((c ^ 48) > 9){
		if(c == '-')	f = -1;
		c = getchar();
	}
	while((c ^ 48) <= 9)	x = (x<<3) + (x<<1) + (c ^ 48),c = getchar();
	return x * f;
}
const int N = 5005,Q = 998244353,M = 16500,IQ = 332748118;
ll ksm(ll x,ll y){
	ll ans = 1;
	while(y){
		if(y & 1)	ans = ans * x % Q;
		x = x * x % Q;
		y >>= 1;
	}
	return ans;
}
ll inv(ll x){
	return ksm(x,Q-2);
}
int re[M];
ll mo(ll x){
	if(x >= Q)	return x-Q;
	return x;
}
ll wn[M];
int m,P,n;
ll F[M],G[M];
void fft(int l1,ll * f,int op = 0){
	for(int i = l1;i < m;i++)	f[i] = 0;
	for(int i = 0;i < m;i++)
		if(i < re[i])	swap(f[i],f[re[i]]);
//	printf("  f[] = ");for(int i = 0;i < m;i++)	printf("%lld%c",f[i]," \n"[i==m-1]);
	for(int i = 2;i <= m;i <<= 1){
		wn[0] = 1;
		if(!op)	wn[1] = ksm(3,(Q-1)/i);
		if(op)	wn[1] = ksm(IQ,(Q-1)/i);
		for(int j = 2;j < (i>>1);j++)	wn[j] = wn[j-1] * wn[1] % Q;
		for(int j = 0;j < m;j += i){
			int k = (i>>1);
			for(int p = 0;p < k;p++){
				ll t = f[j+p],z = wn[p];
				f[j+p] = (t + z * f[j+p+k]) % Q;
				f[j+p+k] = mo(t - z * f[j+p+k] % Q + Q);
			}
		}
//		printf("  i = %d wn[] = ",i);for(int j = 0;j < (i>>1);j++)	printf("%lld%c",wn[j]," \n"[j==(i>>1)-1]);
//		printf("  i = %d\n",i);for(int i = 0;i < m;i++)	printf("%lld%c",f[i]," \n"[i==m-1]);
	}
}
int lo[M];
void ti(int l1,int l2,ll *f,ll *g,ll* res,int L){
	P = lo[l1+l2]+1;
	m = (1<<P);
	for(int i = 0;i < m;i++){
		re[i] = 0;
		for(int j = 0;j < P;j++)
			if(i>>j&1)	re[i] |= (1<<(P-j-1));
	}
	fft(l1,f),fft(l2,g);
//	for(int i = 0;i < m;i++)	printf("%lld%c",f[i]," \n"[i==m-1]);
//	for(int i = 0;i < m;i++)	printf("%lld%c",g[i]," \n"[i==m-1]);
	for(int i = 0;i < m;i++)	f[i] = f[i] * g[i] % Q;
	fft(m,f,1);
	ll im = inv(m);
	for(int i = 0;i < min(L+1,l1+l2-1);i++)	res[i] = f[i] * im % Q;
}
ll f[N][N],p[N];
int T,vis[N],tid,fa[N],dep[N];
vector<int> e[N],son[N];
ll h[N][N],H[N][N],t[N];
ll c[N];
void dfs(int x){
	vis[x] = 1;
	ll W = 0;
	for(auto y:e[x])
		if(fa[x] != y){
			fa[y] = x,dfs(y),dep[x] = max(dep[x],dep[y]+1),W += dep[y];
			son[x].push_back(y);
		}
	if(!son[x].size()){
		f[x][1] = 1,dep[x] = 1;
	}else{
		if(son[x].size() == 1){
			int y = son[x][0];
			for(int i = 1;i <= n;i++)	f[x][i] = f[y][i-1];
			p[y] = 1;
		}else{
			for(int i = 0;i < (int)son[x].size();i++)
				for(int j = 0;j <= n;j++)	h[i][j] = H[i][j] = 0;
			for(int i = 0;i < (int)son[x].size();i++){
				int y = son[x][i];
				for(int p = 0;p <= W;p++)
					if(i)	F[p] = h[i-1][p];
					else	F[p] = (p==0);
				G[0] = 0;
				for(int k = 1;k <= dep[y];k++)	G[k] = f[y][k];
				ti(W+1,dep[y]+1,F,G,h[i],W);
			}
			for(int i = (int)son[x].size()-1;i >= 0;i--){
				int y = son[x][i];
				for(int p = 0;p <= W;p++)
					if(i != (int)son[x].size()-1)	F[p] = H[i+1][p];
					else	F[p] = (p==0);
				G[0] = 0;
				for(int k = 1;k <= dep[y];k++)	G[k] = f[y][k];
				ti(W+1,dep[y]+1,F,G,H[i],W);
			}
			for(int i = 0;i < (int)son[x].size();i++){
				int y = son[x][i];
				for(int k = 0;k <= W;k++){
					F[k] = (k==0),G[k] = (k==0);
					if(i)	F[k] = h[i-1][k];
					if(i != (int)son[x].size()-1)	G[k] = H[i+1][k];
				}
				ti(W+1,W+1,F,G,t,W);
				for(int j = 0;j <= W;j++)	F[j] = t[j],G[j] = inv(W-j);
				ti(W+1,W+1,F,G,c,W+1);
				for(int j = 1;j <= dep[y];j++){
					ll num = c[W-j];
					(f[x][j+1] += f[y][j] * num % Q * j) %= Q;
					(p[y] += f[y][j] * num % Q * j) %= Q;
				}
			}
		}
	}
//	printf("f[%d] = ",x);
//	for(int j = 1;j <= n;j++)	printf("%lld%c",f[x][j]," \n"[j==n]);
}
void df(int x){
	p[x] += p[fa[x]];
	for(auto y:son[x])	df(y);
}
ll aa[N],bb[N];
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i = 2;i <= M-5;i++)	lo[i] = lo[i>>1]+1;
//	int n1,n2;
//	n1 = read(),n2 = read();
//	for(int i = 0;i < n1;i++)	aa[i] = read();
//	for(int i = 0;i < n2;i++)	bb[i] = read();
//	ti(n1,n2,aa,bb,aa);
//	for(int i = 0;i < n1+n2-1;i++)	printf("%d%c",aa[i]," \n"[i==n1+n2-2]);
	tid = read(),T = read();
	while(T--){
		n = read();
		for(int i = 1,x,y;i < n;i++)	x = read(),y = read(),e[x].push_back(y),e[y].push_back(x);
		dfs(1);
		for(int i = 1;i <= n;i++){
			for(auto j:son[i]){
				p[j] = (1-p[j]+Q) % Q;
			}
		}
		df(1);
		ll ans = 0;
		for(int i = 2;i <= n;i++)	(ans += p[i]) %= Q;
		printf("%lld\n",ans);
		for(int i = 1;i <= n;i++){
			vis[i] = dep[i] = fa[i] = p[i] = 0,e[i].clear(),son[i].clear();
			for(int j = 1;j <= n;j++)	f[i][j] = 0;
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}/*
0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4


ans:609523566
*/