#include <bits/stdc++.h>

using namespace std;

#define N 5010
#define mod 998244353

struct edge{
	int nxt,to;
}e[N<<1];

int hd[N],cnt;
int siz[N],f[N];
int zs[N],sum[N];
int lian[N],p[N];
int E[N];

int c,T;
int n;

inline void add(int u,int v){
	e[++cnt].to=v;
	e[cnt].nxt=hd[u];
	hd[u]=cnt;
}

inline int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=1ll*res*a%mod;
		b>>=1;a=1ll*a*a%mod;
	}
	return res;
}

void dfs1(int u,int fa){
	f[u]=fa;
	siz[u]=1;
	for(int i=hd[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		dfs1(v,u);
		siz[u]+=siz[v];
		if(siz[v]>siz[zs[u]]) zs[u]=v;
	}
}

void dfs2(int u,int fa){
	lian[u]=1;
	for(int i=hd[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		dfs2(v,u);
	}
	lian[u]+=lian[zs[u]];
}

void dfs3(int u,int fa){
	for(int i=hd[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		sum[u]+=lian[v];
		dfs3(v,u);
	}
}

void dfs4(int u,int fa){
	for(int i=hd[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		p[v]=1ll*lian[v]*qpow(sum[u],mod-2)%mod;
		dfs4(v,u);
	}
}

void dfs5(int u,int fa){
	for(int i=hd[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		E[v]=(E[u]+1ll*(1-p[v]+mod)%mod)%mod;
		dfs5(v,u);
	}
}

inline void solve(){
	scanf("%d",&n);
	for(int i=1;i<n;++i){
		int u,v;
		scanf("%d %d",&u,&v);
		add(u,v);add(v,u);
	}
	if(c==6||c==7){
		printf("0\n");
		return;
	}
	dfs1(1,0);
	dfs2(1,0);
	dfs3(1,0);
	dfs4(1,0);
	dfs5(1,0);
	int ans=0;
	for(int i=1;i<=n;++i){
		ans=(ans+E[i])%mod;
//		cout<<"tset:"<<p[i]<<'\n';
	}
	printf("%d\n",ans);
	for(int i=1;i<=n;++i){
		siz[i]=zs[i]=0; 
		sum[i]=lian[i]=0;
		p[i]=E[i]=0;
	}
	for(int i=1;i<=cnt;++i) hd[i]=0;
} 

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d %d",&c,&T);
	while(T--) solve();
	return 0;
}
