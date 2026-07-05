#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 5010
#define mod 998244353
int ksm(int x,int y)
{
	if(y==0) return 1;
	int ans=ksm(x,y/2);
	ans=ans*ans%mod;
	if(y%2==1) return ans*x%mod;
	else return ans;
}
int inv(int x)
{
	return ksm(x,mod-2);
}
vector <int> g[N],gg[N];
int n,sz[N],p[N],dp[N][N],l[N][N],r[N][N],a[N][N];
void dfs(int u,int fa)
{
	sz[u]=1;
	for(auto v:gg[u])
	{
		if(v==fa) continue;
		g[u].push_back(v);
		dfs(v,u);
		sz[u]+=sz[v];
	}
	int t=g[u].size();
	if(t==0)
	{
		dp[u][1]=1;
		return;
	}
	else if(t==1)
	{
		p[g[u][0]]=1;
		for(int i=1;i<=n;i++) dp[u][i]=dp[g[u][0]][i-1];
		return;
	}
	l[0][0]=1;
	r[t+1][0]=1;
	for(int i=1;i<=t;i++)
	{
		for(int j=0;j<=n;j++)
		{
			if(l[i-1][j]==0) continue;
			for(int k=0;k<=n-j;k++)
				if(dp[g[u][i-1]][k]!=0)
					l[i][j+k]=(l[i][j+k]+l[i-1][j]*dp[g[u][i-1]][k]%mod)%mod;
		}
	}	
	for(int i=t;i>=1;i--)
	{
		for(int j=0;j<=n;j++)
		{
			if(r[i+1][j]==0) continue;
			for(int k=0;k<=n-j;k++)
				if(dp[g[u][i-1]][k]!=0)
					r[i][j+k]=(r[i][j+k]+r[i+1][j]*dp[g[u][i-1]][k]%mod)%mod;
		}
	}
	for(int i=1;i<=t;i++)
	{
		for(int j=0;j<=n;j++)
		{
			if(l[i-1][j]==0) continue;
			for(int k=0;k<=n-j;k++)
				if(r[i+1][k]!=0)
					a[i][j+k]=(a[i][j+k]+l[i-1][j]*r[i+1][k]%mod)%mod;
		}
	}
		
	for(int i=1;i<=t;i++)
	{
		for(int j=1;j<=n-1;j++)
		{
			if(dp[g[u][i-1]][j]==0) continue;
			for(int k=1;k<=n-j;k++)
			{
				if(a[i][k]==0) continue;
				int tmp=dp[g[u][i-1]][j]*a[i][k]%mod*j%mod*inv(j+k)%mod;
	//			cout<<u<<" "<<i<<" "<<g[u][i-1]<<" "<<j<<" "<<dp[g[u][i-1]][j]<<" "<<k<<" "<<a[i][k]<<" "<<tmp<<endl;
				if(tmp==0) continue;
				dp[u][j+1]=(dp[u][j+1]+tmp)%mod;
				p[g[u][i-1]]=(p[g[u][i-1]]+tmp)%mod;
			}
		}
	}
	for(int i=0;i<=t+1;i++)
	{
		for(int j=0;j<=n;j++)
		{
			a[i][j]=0;
			l[i][j]=0;
			r[i][j]=0;
		}
	}
}
signed main ()
{
//	ios::sync_with_stdio(false);
//	cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int cc,tt;
	cin>>cc>>tt;
	while(tt--)
	{
		memset(dp,0,sizeof(dp));
		memset(sz,0,sizeof(sz));
		memset(p,0,sizeof(p));
		int ans=0;
		cin>>n;
		for(int i=1;i<=n;i++)
		{
			g[i].clear();
			gg[i].clear();
		}
		for(int i=1;i<=n-1;i++)
		{
			int u,v;
			cin>>u>>v;
			gg[u].push_back(v);
			gg[v].push_back(u);
		}
		dfs(1,0);
		for(int i=2;i<=n;i++) ans=(ans+(mod+1-p[i])%mod*sz[i]%mod)%mod;
		cout<<ans<<'\n';
	}
	return 0;
}
//64
