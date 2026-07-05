#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
vector<int>v[5005];
vector<int>s[5005];
int f[5005][5005],dp[2][5005][5005],dep[5005],inv[5005],ans,siz[5005],mxdep[5005],tot,n;
bool vis[5005][5005],fl[5005];
int ksm(int x,int y)
{
	int ans=1;
	while(y)
	{
		if(y&1) ans=1ll*ans*x%mod;
		x=1ll*x*x%mod;
		y>>=1;
	}
	return ans;
}
void dfs(int x,int fa)
{
	dep[x]=dep[fa]+1;
	int sum=0,summ=0;
	dp[fl[x]][x][0]=1;
	siz[x]=1;
	mxdep[x]=1;
	s[x].clear();
	for(auto i:v[x])
	{
		if(i!=fa)
		{
			dfs(i,x);
			mxdep[x]=max(mxdep[x],mxdep[i]+1);
			siz[x]+=siz[i];
			summ+=mxdep[i];
			for(auto it:s[i])
			{
				if(!vis[x][it+1])
				{
					vis[x][it+1]=1;
				}
			}
		}
	}
	for(int i=1;i<=mxdep[x];i++) f[x][i]=0;
	if(v[x].size()==1&&x!=1) tot++,f[x][1]=1,vis[x][1]=1;
	for(int i=1;i<=n;i++) 
	{
		if(vis[x][i])
		s[x].emplace_back(i);
	}
	for(auto i:v[x])
	{
		if(i!=fa)
		{
			sum=0;
			for(auto p:v[x])
			{
				if(p!=fa&&p!=i)
				{
					sum+=mxdep[p];
					fl[i]^=1;
					for(int j=0;j<=sum;j++) dp[fl[i]][i][j]=0;
					for(auto k:s[p])
					{
						for(int j=sum;j>=k;j--)
						{
							dp[fl[i]][i][j]=(dp[fl[i]][i][j]+1ll*f[p][k]*dp[fl[i]^1][i][j-k]%mod)%mod;
						}
					}
				}
			}
		}
	}
	for(auto i:v[x])
	{
		if(i!=fa)
		{
			for(int k=0;k<=summ-mxdep[i];k++)
			{
				for(auto j:s[i])
				{
					f[x][j+1]=(f[x][j+1]+1ll*f[i][j]*dp[fl[i]][i][k]%mod*j%mod*inv[j+k]%mod)%mod;
					ans=(ans+1ll*f[i][j]*dp[fl[i]][i][k]%mod*(siz[x]-siz[i]-1)%mod*j%mod*inv[j+k]%mod)%mod;
				}
			}
			
		}
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int op,t;
	cin>>op>>t;
	for(int i=1;i<=5000;i++) inv[i]=ksm(i,mod-2);
	while(t--)
	{
		cin>>n;
		for(int i=1;i<=n;i++) v[i].clear();
		for(int i=1;i<n;i++)
		{
			int x,y;
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		for(int i=1;i<=n;i++)
		{
			fl[i]=0;
			for(int j=1;j<=n;j++)
			{
				dp[0][i][j]=dp[1][i][j]=vis[i][j]=0;
			}
		}
		ans=0;
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
