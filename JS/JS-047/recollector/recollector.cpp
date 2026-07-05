#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mod 998244353
int c,t,n,dp[1505][1505],f[1505],ff[1505],d[1505],ans,yu[1505],siz[1505];
vector<int> g[1505];
int fastpow(int a,int b)
{
	int res=1;
	while(b)
	{
		if(b&1) res=res*a%mod;
		a=a*a%mod;b>>=1;
	}
	return res;
}
void dfs(int x,int fa)
{
	d[x]=1;siz[x]=1;int flag=0;
	for(int y:g[x])
		if(y!=fa)
			dfs(y,x),d[x]=max(d[x],d[y]+1),siz[x]+=siz[y];
	for(int y:g[x])
		if(y!=fa)
		{
			int sum=0;flag=1;
			memset(ff,0,sizeof(ff));
			memset(f,0,sizeof(f));
			ff[0]=1;
			for(int k:g[x])
			{
				if(k!=fa&&k!=y)
				{
					sum+=d[k];
					for(int j=1;j<=d[k];j++)
						for(int i=sum;i>=j;i--)
						{
							f[i]=(f[i]+dp[k][j]*ff[i-j])%mod;
							//if(i==j) cout<<k<<" "<<j<<" "<<dp[k][j]<<ff[i-j]<<"\n";
						}
					for(int i=0;i<=sum;i++) ff[i]=f[i];
					for(int i=0;i<=sum;i++) f[i]=0;
					//for(int i=0;i<=sum;i++) cout<<f[i]<<" ";
				}
			}
			int pro=0;sum+=d[y];
			for(int j=1;j<=d[y];j++)
				for(int i=sum;i>=j;i--)
				{
					int p=ff[i-j]*dp[y][j]%mod*yu[i]%mod*j%mod;
					pro=(pro+p)%mod;
					dp[x][j+1]=(dp[x][j+1]+p)%mod;
				}
			ans=(ans+(1-pro)*siz[y])%mod;
			//cout<<x<<" "<<y<<" "<<pro<<"\n";
		}
	if(!flag) dp[x][1]=1;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		memset(dp,0,sizeof(dp));
		cin>>n;ans=0;
		for(int i=1;i<=n;i++) g[i].clear(),siz[i]=d[i]=0;
		for(int i=1;i<=n;i++) yu[i]=fastpow(i,mod-2);
		for(int i=1;i<n;i++)
		{
			int u,v;cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		cout<<(ans+mod)%mod<<"\n";
	}
	return 0;
}
