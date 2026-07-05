#include<bits/stdc++.h>
using namespace std;
const int N=5e3+10,mod=998244353;
int id,T,n,ans,inv[N],sz[N],f[N][N],h[N][N],tmp[N];
vector<int> g[N],p[N],q[N];
void dfs(int u,int fa)
{
	sz[u]=1;
	for(int i=1; i<=n; i++)f[u][i]=0;
	int cnt=0,a[N];
	for(int v:g[u])
	{
		if(v==fa)continue;
		dfs(v,u);
		sz[u]+=sz[v];
		a[++cnt]=v;
	}
	for(int k=1; k<=cnt; k++)
	{
		bool flag=0;
		int sum=0;
		for(int v:g[u])
		{
			if(v==fa||v==a[k])continue;
			sum+=sz[v];
			if(!flag)for(int i=sum; i; i--)tmp[i]=f[v][i];
			else
				for(int i:p[k])
					for(int j:q[v])
						tmp[i+j]=(tmp[i+j]+1ll*h[k][i]*f[v][j])%mod;
			for(int i=sum; i; i--)h[k][i]=tmp[i],tmp[i]=0;
			flag=1;
			vector<int>().swap(p[k]);
			for(int i=0; i<=sum; i++)
				if(h[k][i])p[k].emplace_back(i);
		}
		if(!flag)h[k][0]=1;
		vector<int>().swap(p[k]);
		for(int i=0; i<=sum; i++)
			if(h[k][i])p[k].emplace_back(i);
	}
	cnt=0;
	for(int v:g[u])
	{
		if(v==fa)continue;
		cnt++;
		int sum=0;
		for(int i:q[v])
		{
			for(int j:p[cnt])
			{
				int x=1ll*i*inv[i+j]%mod*h[cnt][j]%mod*f[v][i]%mod;
				f[u][i+1]=(f[u][i+1]+x)%mod;
				sum=(sum+x)%mod;
			}
		}
		ans=(ans+1ll*(1-sum+mod)*sz[v])%mod;
		for(int i=0; i<=sz[u]; i++)h[cnt][i]=0;
	}
	if(sz[u]==1)f[u][1]=1;
	vector<int>().swap(q[u]);
	for(int i=0; i<=sz[u]; i++)
		if(f[u][i])q[u].emplace_back(i);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1]=1;
	for(int i=2; i<N; i++)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	cin.tie(0)->sync_with_stdio(0);
	cin>>id>>T;
	while(T--)
	{
		cin>>n;
		for(int i=1; i<=n; i++)vector<int>().swap(g[i]);
		for(int i=1; i<n; i++)
		{
			int x,y;
			cin>>x>>y;
			g[x].emplace_back(y);
			g[y].emplace_back(x);
		}
		ans=0;
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
