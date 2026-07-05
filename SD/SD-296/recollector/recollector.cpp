/*
∑¿Œ±±Í ∂£∫JZOI-zhw ^_^
*/
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5010;
const ll mod=998244353;
int n;
ll sum[N],val[N],f[N],sz[N],son[N],len[N];
vector<int> vc[N];
ll power(ll x,ll y)
{
	ll ans=1;
	while(y)
	{
		if(y&1) ans=ans*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return ans;
}
void dfs1(int u,int fa)
{
	len[u]=sz[u]=1;
	for(int v:vc[u])
	{
		if(v==fa) continue;
		dfs1(v,u);
		if(sz[son[u]]<sz[v])
		{
			son[u]=v;
			len[u]=len[v]+1;
		}
		sz[u]+=sz[v];
	}
}
void dfs2(int u,int fa)
{
	int cnt=0;
	for(int v:vc[u])
	{
		if(v==fa) continue;
		cnt+=len[v];
	}
	for(int v:vc[u])
	{
		if(v==fa) continue;
		f[v]=(f[u]+(cnt-len[v])*val[cnt]%mod*sum[cnt-1]%mod)%mod;
		//cout<<v<<" "<<cnt-len[v]<<" "<<cnt<<" "<<len[v]<<"\n";
		dfs2(v,u);
	}
}
void solve()
{
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		vc[u].push_back(v);
		vc[v].push_back(u);
	}
	for(int i=0;i<=n;i++)
	{
		sum[i]=val[i]=f[i]=sz[i]=son[i]=len[i]=0;
	}
	sum[0]=1;
	for(int i=1;i<=n;i++) sum[i]=sum[i-1]*i%mod;
	val[n]=power(sum[n],mod-2);
	for(int i=n-1;i>=0;i--) val[i]=val[i+1]*(i+1)%mod;
	
	/*for(int i=0;i<=n;i++)
	{
		cout<<sum[i]*val[i]%mod<<" ";
	}*/
	
	dfs1(1,-1);
	dfs2(1,-1);
	ll ans=0;
	for(int i=1;i<=n;i++)
	{
		ans=(ans+f[i])%mod;
		//cout<<f[i]<<" ";
		//cout<<sum[i]<<" "<<val[i]<<" "<<sum[i]*val[i]%mod<<"\n";
	}
	cout<<ans<<"\n";
	for(int i=1;i<=n;i++) vc[i].clear();
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

0 1
5
1 2
2 3
3 4
4 5

*/
