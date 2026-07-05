#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
long long f[5005],d[5005],siz[5005],n,ans;
vector<int> g[5005];
long long kuai(long long a,long long b)
{
	if(b==0)return 1;
	long long x=kuai(a,b/2);
	long long ans=x*x%mod;
	if(b%2==1)ans*=a;
	return ans%mod;
}
void dfs(int u,int fa)
{
	siz[u]=1;
	d[u]=1;
	f[u]=0;
	if(g[u].size()==1&&fa!=0)return;
	long long l1=0,l2=0,l3=0;
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v!=fa)
		{
			dfs(v,u);
			siz[u]+=siz[v];
		}
	}
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v!=fa)
		{
			l1+=(siz[u]-1-siz[v])*d[v];
			l2+=d[v]*d[v];
			l3+=d[v];
			l2%=mod,l2%=mod,l3%=mod;
		}
	}
	d[u]=l2*kuai(l3,mod-2)%mod+1;
	f[u]=l1*kuai(l3,mod-2)%mod;
	d[u]%=mod,f[u]%=mod;
	ans+=f[u];
	ans%=mod;
	return;
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int t,rp;
	cin>>rp>>t;
	while(t--)
	{
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<endl;
	}
	
	return 0;
}
