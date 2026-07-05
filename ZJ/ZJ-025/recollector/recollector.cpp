#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
const int N=5e3+5,mod=998244353;
vector<int>G[N];
int inv[N],Siz[N],sz[N],siz[N],f[N][N],g[N][N],ff[N][N],gg[N][N],tf[N][N],tg[N][N];
void init(){inv[1]=1;for(int i=2;i<N;++i)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;}
inline void add(int &x,int y){x+=y;if(x>=mod)x-=mod;}
void dp(int u,int v)
{
	for(int i=0;i<=siz[u];++i)for(int j=0;j<=sz[u];++j)if(ff[i][j]||gg[i][j])for(int k=0;k<=sz[v];++k)
	{
		add(tf[i+k][j],1ll*ff[i][j]*f[v][k]%mod);
		add(tg[i+k][j],1ll*gg[i][j]*f[v][k]%mod);
		add(tg[i+k][j],1ll*g[v][k]*ff[i][j]%mod);
		add(tg[i+k][j],1ll*Siz[v]*ff[i][j]%mod*f[v][k]%mod);
	}
	for(int i=0;i<=siz[u];++i)for(int k=0;k<=sz[v];++k)
	{
		add(tf[i+k][k],1ll*ff[i][0]*f[v][k]%mod);
		add(tg[i+k][k],1ll*gg[i][0]*f[v][k]%mod);
		add(tg[i+k][k],1ll*g[v][k]*ff[i][0]%mod);
	}
	sz[u]=max(sz[u],sz[v]),siz[u]+=sz[v],Siz[u]+=Siz[v];
	for(int i=0;i<=siz[u];++i)for(int j=0;j<=sz[u];++j)ff[i][j]=tf[i][j],gg[i][j]=tg[i][j],tf[i][j]=tg[i][j]=0;
}
void dfs(int u,int fa)
{
	if(fa)G[u].erase(find(G[u].begin(),G[u].end(),fa));
	if(!G[u].size()){f[u][1]=Siz[u]=sz[u]=1;return;}
	for(int v:G[u])dfs(v,u);
	ff[0][0]=1,sz[u]=siz[u]=Siz[u]=0;
	for(int v:G[u])dp(u,v);
	for(int i=0;i<=siz[u];++i)for(int j=0;j<=sz[u];++j)
	{
		add(f[u][j+1],1ll*inv[i]*j%mod*ff[i][j]%mod),add(g[u][j+1],1ll*inv[i]*j%mod*gg[i][j]%mod);
		ff[i][j]=gg[i][j]=0;
	}
	++sz[u],++Siz[u];
}
void ATRI()
{
	int n;cin>>n;
	for(int i=1;i<=n;++i)G[i].clear();
	for(int i=1,u,v;i<n;++i)cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
	for(int i=1;i<=n;++i)for(int j=0;j<=n;++j)f[i][j]=g[i][j]=0;
	dfs(1,0);
	int ans=0;
	for(int i=0;i<=sz[1];++i)add(ans,g[1][i]);
	cout<<ans<<"\n";
}
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();int c,t;cin>>c>>t;while(t--)ATRI();
	return 0;
}