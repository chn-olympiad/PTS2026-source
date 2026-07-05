#include<bits/stdc++.h>
#define pb push_back
#define ll long long 
#define vi vector<int>
using namespace std;
inline int rd(){
	int x=0,y=1;char c=getchar();
	for(;c<'0'||c>'9';c=getchar())if(c=='-')y=-1;
	for(;c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c^48);
	return x*y;
}
const int N=5e3+5,mod=998244353;
int n,f[N][N],ans,t,inv[N],h[N],sz[N],g[N][N],tmp[N],dep[N];
vi e[N];
int ksm(int x,int y=mod-2){
	int res=1;
	for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)res=1ll*res*x%mod;
	return res;
}
void add(int &x,int y){
	x+=y;if(x>=mod)x-=mod;
}
void calc(int *f,int *g,int *h,int n,int m){
	int coef=ksm(f[m]);
	for(int i=n+m;i>=m;i--){
		g[i-m]=1ll*coef*h[i]%mod;
		for(int j=1;j<m;j++)
			add(h[i-m+j],mod-1ll*g[i-m]*f[j]%mod);
	}
}
void dfs(int u,int fa){
	sz[u]=1;
	g[u][0]=1;
	dep[u]=0;
	int sum=0;
	for(auto v:e[u])if(v^fa){
		dfs(v,u);
		dep[u]=max(dep[u],dep[v]);
		for(int i=0;i<=sz[u]+sz[v];i++)h[i]=0;
		for(int j=0;j<=dep[v];j++)
			for(int i=0;i<=sum;i++)
				h[i+j]=(h[i+j]+1ll*g[u][i]*f[v][j])%mod;
		sum+=dep[v];
		sz[u]+=sz[v];
		for(int i=0;i<=sz[u];i++)g[u][i]=h[i];
	}
	dep[u]++;
	if(u!=1&&e[u].size()==1){
		f[u][1]=1;
		return ;
	}
	for(auto v:e[u])if(v^fa){
		for(int i=0;i<=sz[u];i++)h[i]=g[u][i],tmp[i]=0;
		calc(f[v],tmp,h,sz[u]-sz[v],dep[v]);
		for(int i=0;i<=sz[v];i++)if(f[v][i])
			for(int j=0;j<=sz[u]-sz[v]-1;j++)if(tmp[j]){
				int coef=1ll*f[v][i]*tmp[j]%mod*i%mod*inv[i+j]%mod;
				add(f[u][i+1],coef);
				ans=(ans+1ll*coef*(sz[u]-sz[v]-1))%mod;
			}
	}
}
void sol(){
	n=rd();
	ans=0;
	for(int i=1;i<=n;i++){
		e[i].clear();
		for(int j=0;j<=sz[i];j++)f[i][j]=g[i][j]=0;
	}
	memset(tmp,0,sizeof tmp);
	memset(h,0,sizeof h);
	for(int i=1,u,v;i<n;i++)
		u=rd(),v=rd(),e[u].pb(v),e[v].pb(u);
	dfs(1,0);
	cout<<ans<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[0]=1;
	for(int i=1;i<N;i++)inv[i]=ksm(i);
	rd();
	for(t=rd();t--;)sol();
	return 0;
}