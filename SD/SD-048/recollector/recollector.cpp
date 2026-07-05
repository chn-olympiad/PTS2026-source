#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N=5.01e3,mod=998244353;
int C,T;
int n;
vector<int> g[N]; 
int p[N][N],ans,dep[N],P[N],cnt[N],inv[N];
int b[N][N],ch[N],tot,s[N],B[N],suf[N];

inline int fpow(long long x,int y=mod-2){int z=1;
while(y){if(y&1)z=x*z%mod;x=x*x%mod,y/=2;}return z;}

void dfs(int u,int from){
	cnt[u]=1;
	dep[u]=0;
	bool is_leaf=true;
	for(unsigned i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(v==from)continue;
		is_leaf=false;
		dfs(v,u);
		cnt[u]+=cnt[v];
		dep[u]=max(dep[u],dep[v]);
	}
	if(!is_leaf){
		++dep[u];
	}else p[u][0]=1;
	tot=0;
	b[0][0]=1;
	for(unsigned i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(v==from)continue;
		ch[++tot]=v;
		s[tot]=s[tot-1]+dep[v]+1;
		for(int x=0;x<=s[tot];x++)b[tot][x]=0;
		for(int x=0;x<=s[tot-1];x++){
			for(int y=0;y<=dep[v];y++){
				(b[tot][x+y+1]+=b[tot-1][x]*p[v][y])%=mod;
			}
		}
	}
	for(int i=1;i<=tot;i++){
		int v=ch[i];
		int S=s[tot]-dep[v]-1;
		for(int x=S,a=dep[v];x>=0;x--,a--){
			B[x]=b[tot][x+dep[v]+1];
			for(int y=max(a,0ll);y<dep[v];y++){
				(B[x]-=p[v][y]*B[x+dep[v]-y])%=mod;
			}
			(B[x]*=fpow(p[v][dep[v]]))%=mod;
		}
		int sump=0;
		for(int x=0;x<=S;x++){
			for(int y=0;y<=dep[v];y++){
				int _p=B[x]*p[v][y]%mod*inv[x+y+1]%mod*(y+1)%mod;
				(sump+=_p)%=mod;
				(p[u][y+1]+=_p)%=mod;
			}
		}
		(ans+=(1-sump)*cnt[v])%=mod;
	}
	return;
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	for(int i=0;i<N;i++)inv[i]=fpow(i);
	while(T--){
		scanf("%lld",&n);
		for(int i=1;i<=n;i++){
			g[i].resize(0);
			for(int j=0;j<=n;j++)p[i][j]=0;
			dep[i]=0;
		}
		ans=0;
		for(int i=1,u,v;i<n;i++){
			scanf("%lld%lld",&u,&v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		(ans+=mod)%=mod;
		printf("%lld\n",ans);
	}
    return 0;
}



