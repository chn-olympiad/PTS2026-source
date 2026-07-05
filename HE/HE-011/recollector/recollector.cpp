#include<bits/stdc++.h>
using namespace std;
#define ll long long 
#define pb push_back
const int N=5e3+10;
const int mod=998244353;
int ID,T;
int n;
int inv[N];
vector<int>GG[N];
int fa[N],siz[N],dep[N],Mx[N];
int f[N][N],g[N][N],F[N],G[N],S[N],suf[N],Suf[N],pre[N][N],A[N];
int ans;
mt19937 rnd(time(0)) ;

void Add(int &x,int y) { x = (x+y<mod) ? x+y : x+y-mod ; }

void Del(int &x,int y) { x = (x-y>=0) ? x-y : x-y+mod ; }

int Fp(int x,int k){
	int ans=1;
	while(k){
		if(k&1) ans=1ll*ans*x%mod;
		x=1ll*x*x%mod;
		k>>=1;
	}
	return ans;
}

void DFS(int u){
	for(int i=0;i<=siz[u];i++) f[u][i]=g[u][i]=0;
	siz[u]=1; dep[u]=dep[fa[u]]+1; Mx[u]=dep[u];
	g[u][0]=1;
	shuffle(GG[u].begin(),GG[u].end(),rnd);
	for(auto v : GG[u]){
		if(v==fa[u]) continue;
		fa[v]=u; DFS(v);
		Mx[u]=max(Mx[u],Mx[v]);
		for(int i=0;i<=siz[u];i++) pre[v][i]=g[u][i];
		S[v]=siz[u];
		for(int i=0;i<=siz[u]+siz[v];i++) G[i]=0;
		for(int i=0;i<=siz[u];i++){
			int x=g[u][i];
			if(!x) continue;
			for(int j=0;j<=siz[v];j++){
				int y=f[v][j];
				if(!y) continue;
				Add(G[i+j],1ll*x*y%mod);
			}
		}
		siz[u]+=siz[v];
		for(int i=0;i<=siz[u];i++) g[u][i]=G[i];
	}
	int tot=0;
	for(auto v : GG[u]){
		if(v==fa[u]) continue;
		A[++tot]=v;
	}
	for(int i=0;i<=siz[u];i++) f[u][i]=0;
	if(!tot) f[u][1]=1;
	int now=0;
	suf[0]=1;
	for(int i=tot;i;i--){
		int v=A[i];
		for(int i=0;i<=now+S[v];i++) F[i]=0;
		for(int i=0;i<=S[v];i++){
			int x=pre[v][i];
			if(!x) continue;
			for(int j=0;j<=now;j++){
				int y=suf[j];
				if(!y) continue;
				Add(F[i+j],1ll*x*y%mod);
			}
		}
		for(int i=0;i<=siz[u]-siz[v];i++){
			for(int j=0;j<=siz[v];j++){
				ll P=1ll*j*inv[i+j]%mod;
				ll p=(1ll-P+mod)%mod;
				Add(ans,1ll*F[i]*f[v][j]%mod*p%mod*siz[v]%mod);
				Add(f[u][j+1],1ll*F[i]*f[v][j]%mod*P%mod);
			}
		}	
		for(int i=0;i<=now+siz[v];i++) Suf[i]=0;
		for(int i=0;i<=now;i++){
			int x=suf[i];
			if(!x) continue;
			for(int j=0;j<=siz[v];j++){
				int y=f[v][j];
				if(!y) continue;
				Add(Suf[i+j],1ll*x*y%mod);
			}
		}
		now+=siz[v];
		for(int i=0;i<=now;i++) suf[i]=Suf[i];
	}
}

void Solve(){
	ans=0;
	scanf("%d",&n);
	for(int i=1;i<=n;i++) inv[i]=Fp(i,mod-2);
	for(int i=1;i<=n;i++) fa[i]=0,GG[i].clear();
	int u,v;
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		GG[u].pb(v); GG[v].pb(u);
	}
	DFS(1);
	printf("%d\n",ans);
}
	
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&ID,&T);
	while(T--) Solve();
	//cerr<<clock()*1.0/CLOCKS_PER_SEC<<endl;
	return 0;
}
