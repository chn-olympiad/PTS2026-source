#include<bits/stdc++.h>
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef unsigned __int128 ulll;
typedef double db;
typedef long double ld;
#define fir first
#define sec second
#define pb push_back
#define ppc __builtin_popcountll
using namespace std;
void rd(){}
template<typename T,typename ...U> void rd(T &x,U &...arg){
	x=0;int f=1,c=getchar();
	while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9') x=x*10+c-48,c=getchar();
	x*=f;rd(arg...);
}

bool Mbe;

const int maxn=5005,maxv=1e4+5,P=998244353;
template<typename T> inline void inc(T &x,T y){(x+=y)>=P?(x-=P):0;}
template<typename T> inline T mod(T n){return n>=P?n-P:n;}
inline ll fpow(ll n,ll x){ll s=1;while(x){if(x&1) s=s*n%P;x>>=1,n=n*n%P;}return s;}

ll iv[maxv];

int testid,N;
ll ans;
vector<int> E[maxn];

ll f[maxn][maxn],g[maxn],__g[maxn];
int sz[maxn];
void dfs1(int u,int fa){
	sz[u]=1;
	int son=0;
	for(int v:E[u]) if(v!=fa){
		dfs1(v,u);
		sz[u]+=sz[v];
		if(sz[v]>sz[son]) son=v;
	}
//	cerr<<"son["<<u<<"] = "<<son<<"\n";
	if(!son){
		f[u][1]=1;
		return;
	}

	for(int i=0;i<=sz[u];i++) f[u][i]=0,g[i]=0;

	//calc son
	sz[u]=0;
	g[0]=1;
	for(int v:E[u]) if(v!=fa&&v!=son){
		for(int i=0;i<=sz[u];i++){
			for(int j=0;j<=sz[v];j++){
				inc(__g[i+j],g[i]*f[v][j]%P);
			}
		}
		sz[u]+=sz[v];
		for(int i=0;i<=sz[u];i++) g[i]=__g[i],__g[i]=0;
	}
//	cerr<<"g = ";
//	for(int i=0;i<=sz[u];i++) cerr<<g[i]<<" \n"[i==sz[u]];
	for(int i=1;i<=sz[son];i++){
		for(int j=0;j<=sz[u];j++){
			ll t=f[son][i]*g[j]%P*iv[i+j]%P;
			inc(f[u][i+1],t*i%P);
			inc(ans,t*j%P*sz[son]%P);
		}
	}

	//calc others
	for(int i=0;i<=sz[u];i++){
		for(int j=0;j<=sz[son];j++){
			inc(__g[i+j],g[i]*f[son][j]%P);
		}
	}
	sz[u]+=sz[son];
	for(int i=0;i<=sz[u];i++) g[i]=__g[i],__g[i]=0;
//	cerr<<"gnow = ";
//	for(int i=0;i<=sz[u];i++) cerr<<g[i]<<" \n"[i==sz[u]];
	for(int v:E[u]) if(v!=fa&&v!=son){
//		cerr<<"v = "<<v<<"\n";
		int m=-1;
		for(int i=0;i<=sz[v];i++){
			if(f[v][i]){
				m=i;
				break;
			}
		}
		if(m==-1) continue;
		ll inv=fpow(f[v][m],P-2);
		for(int i=0;i<=sz[u]-sz[v];i++){
			for(int j=m;j<=min(sz[v],i+m);j++){
				inc(__g[i],__g[i+m-j]*f[v][j]%P);
			}
			__g[i]=mod(g[i+m]+P-__g[i])*inv%P;
		}
//		cerr<<"__g = ";
//		for(int i=0;i<=sz[u];i++) cerr<<__g[i]<<" \n"[i==sz[u]];
		for(int i=0;i<=sz[v];i++){
			for(int j=0;j<=sz[u]-sz[v];j++){
				ll t=f[v][i]*__g[j]%P*iv[i+j]%P;
				inc(f[u][i+1],t*i%P);
				inc(ans,t*j%P*sz[v]%P);
			}
		}
		for(int i=0;i<=sz[u];i++) __g[i]=0;
	}

	sz[u]++;
//	cerr<<"sz["<<u<<"] = "<<sz[u]<<"\n";
//	for(int i=0;i<=sz[u];i++) cerr<<f[u][i]<<" \n"[i==sz[u]];
}

void __main(){
	rd(N);

	ans=0;
	for(int i=1;i<=N;i++){
		E[i].clear();
	}

	for(int i=1,u,v;i<N;i++){
		rd(u,v);
		E[u].pb(v);
		E[v].pb(u);
	}

	dfs1(1,0);
	printf("%lld\n",ans);
}

bool Med;

int main(){
	cerr<<(&Mbe-&Med)/1048576.0L<<" MB\n";

	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	freopen("1.out","w",stdout);

	iv[1]=1;
	for(int i=2;i<maxv;i++) iv[i]=(P-P/i)*iv[P%i]%P;

	int T;
	rd(testid,T);
	while(T--) __main();
	return 0;
}
