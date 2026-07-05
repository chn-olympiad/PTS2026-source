#include<bits/stdc++.h>
#define gt getchar
#define pt putchar
#define fst first
#define scd second
#define pb push_back
#define eb emplace_back
#define SZ(s) ((int)s.size())
#define all(s) s.begin(),s.end()
typedef long long ll;
typedef double db;
typedef long double ld;
typedef unsigned long long ull;
typedef unsigned int uint;
const int N=5005;
const int mod=998244353;
using namespace std;
typedef pair<int,int> pii;
template<class T,class I> inline bool chkmax(T &a,I b){return a<b?a=b,1:0;}
template<class T,class I> inline bool chkmin(T &a,I b){return a>b?a=b,1:0;}
inline bool __(char ch){return ch>=48&&ch<=57;}
template<class T> inline void read(T &x){
	x=0;bool sgn=0;char ch=gt();
	while(!__(ch)) sgn|=(ch=='-'),ch=gt();
	while(__(ch)) x=(x<<1)+(x<<3)+(ch&15),ch=gt();
	if(sgn) x=-x;
}
template<class T,class ...I> inline void read(T &x,I &...x1){
	read(x);
	read(x1...);
}
template<class T> inline void print(T x){
	static char stk[70];short top=0;
	if(x<0) pt('-');
	do{stk[++top]=((x<0)?(-(x%10)+48):(x%10+48)),x/=10;}while(x);
	while(top) pt(stk[top--]);
}
template<class T> inline void printsp(T x){
	print(x);
	putchar(' ');
}
template<class T> inline void println(T x){
	print(x);
	putchar('\n');
}
int c,T,n,Inv[N],f[N][N],ans,fa[N],siz[N],g[N],h[N];
vector<int> ed[N];
inline void add(int &a,int b){
	a+=b;
	if(a>=mod) a-=mod;
}
inline void del(int &a,int b){
	a-=b;
	if(a<0) a+=mod;
}
inline int ksm(int a,int b){
	int res=1;a%=mod;
	while(b){
		if(b&1) res=1ll*res*a%mod;
		a=1ll*a*a%mod,b>>=1;
	}
	return res;
}
inline int inv(int x){return ksm(x,mod-2);}
int d[N],S[N],G[N],son[N],F[N];
void rdfs(int u){
	d[u]=S[u]=1,son[u]=0;
	for(int v:ed[u]){
		if(v==fa[u]) continue;
		fa[v]=u,rdfs(v);
		S[u]+=S[v];
		if(chkmax(d[u],d[v]+1)) son[u]=v;
	}
}
void dfs(int u){
	siz[u]=1;
	if(fa[u]&&SZ(ed[u])==1){
		f[u][1]=1;
		return;
	}
	for(int v:ed[u]){
		if(v==fa[u]) continue;
		dfs(v);
		siz[u]+=siz[v];
	}
	fill(g,g+siz[u]+1,0);
	fill(F,F+siz[u]+1,0);
	g[0]=siz[u]=1;
	for(int v:ed[u]){
		if(v==fa[u]||v==son[u]) continue;
		for(int i=0;i<=siz[u];++i) for(int j=1;j<=d[v];++j) add(f[u][i+j],1ll*g[i]*f[v][j]%mod);
		siz[u]+=d[v];
		for(int i=0;i<=siz[u];++i) g[i]=f[u][i],f[u][i]=0;
	}
	int v=son[u];
	for(int i=0;i<=siz[u];++i) h[i]=g[i];
	for(int i=1;i<=d[v];++i){
		for(int j=0;j<=siz[u];++j){
			int w=1ll*f[v][i]*h[j]%mod*i%mod*Inv[i+j]%mod;
			add(F[i+1],w),add(ans,1ll*w*(S[u]-S[v]-1)%mod);
		}
	}
	for(int i=0;i<=siz[u];++i) for(int j=1;j<=d[v];++j) add(f[u][i+j],1ll*g[i]*f[v][j]%mod);
	siz[u]+=d[v];
	for(int i=0;i<=siz[u];++i) g[i]=f[u][i],f[u][i]=0;
	for(int v:ed[u]){
		if(v==fa[u]||v==son[u]) continue;
		for(int i=0;i<=siz[u];++i) G[i]=g[i],h[i]=0;
		int iv=inv(f[v][d[v]]);
		for(int i=siz[u];i>=d[v];--i){
			if(!G[i]) continue;
			int c=1ll*G[i]*iv%mod;
			add(h[i-d[v]],c);
			for(int j=1;j<=d[v];++j) del(G[i-d[v]+j],1ll*c*f[v][j]%mod);
		}
		for(int i=1;i<=d[v];++i){
			for(int j=0;j<=siz[u]-d[v];++j){
				int w=1ll*f[v][i]*h[j]%mod*i%mod*Inv[i+j]%mod;
				add(F[i+1],w),add(ans,1ll*w*(S[u]-S[v]-1)%mod);
			}
		}
	}
	for(int i=0;i<=d[u];++i) f[u][i]=F[i];
}
inline void solve(){
	read(n);
	for(int i=1;i<=n;++i) ed[i].clear();
	for(int u,v,i=1;i<n;++i){
		read(u,v);
		ed[u].eb(v),ed[v].eb(u);
	}
	Inv[1]=1;
	for(int i=2;i<=n;++i) Inv[i]=1ll*(mod-mod/i)*Inv[mod%i]%mod;
	for(int i=1;i<=n;++i) for(int j=0;j<=n;++j) f[i][j]=0;
	ans=0;
	rdfs(1);
	dfs(1);
	println(ans);
}
#define file(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
signed main(){
	file("recollector");
	read(c,T);
	while(T--) solve();
	return 0;
}
