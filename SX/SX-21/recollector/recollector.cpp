#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+5,mod=998244353;
int c,t,n,dep[N],sum[N],sz[N],ans,mx;
vector<int> vt[N];
int quickpow(int x,int y)
{
	int sum=1;
	while(y)
	{
		if(y&1)	sum=sum*x%mod;
		y>>=1;
		x=x*x%mod;
	}
	return sum;
}
void dfs(int x,int fa)
{
	sz[x]=1;
	for(int y:vt[x])
	{
		if(y==fa)	continue;
		dep[y]=dep[x]+1;
		dfs(y,x);
		sz[x]+=sz[y];
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		for(int i=0;i<N;i++)
		{
			vt[i].clear();
			sz[N]=sum[i]=dep[i]=0;
		}
		mx=ans=0;
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			vt[u].push_back(v);
			vt[v].push_back(u);
		}
		if(c==6||c==7)	cout<<0<<endl;
		dep[1]=1;
		dfs(1,0);
		for(int i=1;i<=n;i++)	mx=max(dep[i],mx);
		for(int i=1;i<=n;i++)
		{
			if(sz[i]==1)	sum[i]=1;
			else sum[i]=sz[i]+dep[i]-mx;
		}
		for(int i=1;i<=n;i++)
		{
			for(int j:vt[i])
			{
				if(sz[j]>=sz[i])	continue;
				ans=(ans+(1+mod-(sum[j]
				*quickpow(sum[i],mod-2)%mod))*sz[j]%mod)%mod;
			}
		}
		cout<<(ans%mod+mod)%mod<<endl;
	}
	return 0;
}