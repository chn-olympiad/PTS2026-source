#include<bits/stdc++.h>
using namespace std;
const int N=5005;
const int mod=998244353;
int c,T;
int n;
vector<int> G[N];
int siz[N];
int tmp[N],tmp2[N];
int f[N][N],g[N][N],ans[N][N];
int qpow(int n,int m)
{
	int ans=1;
	while(m)
	{
		if(m&1)ans=1ll*ans*n%mod;
		n=1ll*n*n%mod;
		m>>=1;
	}
	return ans;
}
int inv[N];
int Siz[N];
int ANS;
int g2[N*2][N],g3[N*2][N];
int cntd;
int ls[N*2],rs[N*2];
int sz[N*2],sz2[N*2];
int ID[N];
int solve1(int u,int fa,int l,int r)
{
	int now=++cntd;
	if(l==r)
	{
		int v=G[u][l];
		if(v==fa)
		{
			sz[now]=0;
			g2[now][0]=1;
		}
		else
		{
			for(int i=0;i<=siz[v];++i)g2[now][i]=f[v][i];
			sz[now]=siz[v];
		}
		return now;
	}
	int mid=(l+r)>>1;
	ls[now]=solve1(u,fa,l,mid);
	rs[now]=solve1(u,fa,mid+1,r);
	for(int i=0;i<=sz[ls[now]];++i)
		for(int j=0;j<=sz[rs[now]];++j)
			g2[now][i+j]=(g2[now][i+j]+1ll*g2[ls[now]][i]*g2[rs[now]][j])%mod;
	sz[now]=sz[ls[now]]+sz[rs[now]];
	return now;
}
void solve2(int id,int l,int r)
{
	if(l==r)
	{
		ID[l]=id;
		return ;
	}
	int mid=(l+r)>>1;
	for(int i=0;i<=sz2[id];++i)
		for(int j=0;j<=sz[rs[id]];++j)
			g3[ls[id]][i+j]=(g3[ls[id]][i+j]+1ll*g3[id][i]*g2[rs[id]][j])%mod;
	for(int i=0;i<=sz2[id];++i)
		for(int j=0;j<=sz[ls[id]];++j)
			g3[rs[id]][i+j]=(g3[rs[id]][i+j]+1ll*g3[id][i]*g2[ls[id]][j])%mod;
	sz2[ls[id]]=sz2[id]+sz[rs[id]];
	sz2[rs[id]]=sz2[id]+sz[ls[id]];
	solve2(ls[id],l,mid);
	solve2(rs[id],mid+1,r);
}
void dfs(int u,int fa)
{
	Siz[u]=1;
	
	g[u][0]=1;
	for(int i=0;i<G[u].size();++i)
	{
		int v=G[u][i];
		if(v==fa)continue;
		dfs(v,u);
		Siz[u]+=Siz[v];
	}
	siz[u]=0;
	for(int i=0;i<G[u].size();++i)
	{
		int v=G[u][i];
		if(v==fa)continue;
		for(int j=0;j<=siz[u];++j)tmp[j]=g[u][j],g[u][j]=0,tmp2[j]=ans[u][j],ans[u][j]=0;
		for(int j=0;j<=siz[u];++j)
		{
			for(int k=1;k<=siz[v];++k)
			{
				ans[u][j+k]=(ans[u][j+k]+1ll*tmp[j]*f[v][k]%mod*k%mod*(Siz[u]-1-siz[v]))%mod;
				g[u][j+k]=(g[u][j+k]+1ll*tmp[j]*f[v][k])%mod;
				ans[u][j+k]=(ans[u][j+k]+1ll*tmp2[j]*f[v][k])%mod;
			}
		}
		siz[u]+=siz[v];
	}
	for(int k=0;k<=siz[u];++k)ANS=(ANS+1ll*ans[u][k]*inv[k])%mod;
	if(fa&&G[u].size()==1)
	{
		f[u][1]=1;
	}
	else
	{
		int rt=solve1(u,fa,0,G[u].size()-1);
		sz2[rt]=0;
		g3[rt][0]=1;
		solve2(rt,0,G[u].size()-1);
		
		for(int i=0;i<G[u].size();++i)
		{
			int v=G[u][i];
			if(v==fa)continue;
			for(int j=1;j<=siz[v];++j)
			{
				for(int k=0;k<=sz2[ID[i]];++k)
					f[u][j+1]=(f[u][j+1]+1ll*f[v][j]*g3[ID[i]][k]%mod*inv[j+k]%mod*j)%mod;
			}
		}
		for(int i=0;i<=cntd;++i)
		{
			for(int j=0;j<=sz[i];++j)g2[i][j]=0;
			for(int j=0;j<=sz2[i];++j)g3[i][j]=0;
		}
		cntd=0;
	}
	siz[u]++;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	for(int i=0;i<N;++i)inv[i]=qpow(i,mod-2);
	cin>>c>>T;
	while(T--)
	{
		for(int i=1;i<=n;++i)G[i].clear();
		for(int i=0;i<=n;++i)
			for(int j=0;j<=Siz[i];++j)
				f[i][j]=g[i][j]=ans[i][j]=0;
		ANS=0;
		cin>>n;
		for(int i=1;i<n;++i)
		{
			int u,v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,0);
		cout<<ANS<<'\n';
	}
	return 0;
}
