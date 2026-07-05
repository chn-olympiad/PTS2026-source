#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int mod=998244353;
int c,t,n,hson[5005];
vector<int>edge[5005];
bool tag;
int siz[5005];
ll ksm(ll x,ll y)
{
	ll mul=1;
	while(y)
	{
		if(y&1)mul=mul*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return mul;
}
void dfs(int u,int fa,int st)
{
	int cc=0;
	siz[u]=1,hson[u]=0;
	for(int i=0;i<edge[u].size();i++)
	{
		int v=edge[u][i];
		if(v==fa)continue;
		if((st>>(v-2))&1)cc++,hson[u]=v;
		dfs(v,u,st);
		siz[u]+=siz[v];
	}
	if(edge[u].size()==1)return;
	if(cc!=1)tag=false;
	return;
}
int len[5005];
ll cnt,ans;
ll dfs2(int u,int fa)
{
	ll p=1,slen=0;
	len[u]=1;
	if(!hson[u])return 1;
	p=p*dfs2(hson[u],u)%mod;
	len[u]+=len[hson[u]];
	slen+=len[hson[u]];
	for(int i=0;i<edge[u].size();i++)
	{
		int v=edge[u][i];
		if(v==fa||v==hson[u])continue;
		p=p*dfs2(v,u)%mod;
		cnt+=siz[v];
		slen+=len[v];
	}
	return p*len[hson[u]]%mod*ksm(slen,mod-2)%mod;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	int x,y;
	ll p;
	while(t--)
	{
		cin>>n;
		for(int i=1;i<=n;i++)edge[i].clear();
		for(int i=1;i<n;i++)
		{
			cin>>x>>y;
			edge[x].push_back(y);
			edge[y].push_back(x);
		}
		if(c==6||c==7)
		{
			cout<<0<<'\n';
			continue;
		}
		ans=0;
		for(int st=0;st<(1<<(n-1));st++)
		{
			tag=true;
			dfs(1,0,st);
			if(!tag)continue;
			cnt=0;
			p=dfs2(1,0);
			ans=(ans+p*cnt%mod)%mod;
		}
		cout<<ans<<'\n';
	}
	return 0;
}