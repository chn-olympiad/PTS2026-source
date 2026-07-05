#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define pb push_back
#define fi first
#define se second
const int N=1e5+10;
const int P=998244353;

int fpm(int a,int n)
{
	int res=1;
	while(n)
	{
		if(n&1)res=res*a%P;
		a=a*a%P;
		n>>=1;
	}
	return res;
}
int inv(int x){
	return fpm(x,P-2);
}

int n,ans;
int fa[N],f[N],sz[N],s[N];
vector<int> e[N];

void dfs1(int u,int fa1=0)
{
	fa[u]=fa1;
	for(auto v:e[u])
	{
		if(v==fa1)continue;
		dfs1(v,u);
		s[u]+=sz[v];
	}
	sz[u]=s[u];
	for(auto v:e[u])
	{
		if(v==fa[u])continue;
		sz[u]=(sz[u]+sz[v]*sz[v])%P;
	}
//	cout<<u<<' '<<sz[u]<<' '<<s[u]<<'\n';
	sz[u]=sz[u]*inv(s[u])%P;
	if(e[u].size()==1)sz[u]=1;
}
void dfs2(int u)
{
	if(u!=1)
	{
		f[u]=f[fa[u]]+(s[fa[u]]-sz[u])*inv(s[fa[u]])%P;
		f[u]%=P;
	}
	for(auto v:e[u])
	{
		if(v==fa[u])continue;
		dfs2(v);
	}
}

void solve()
{
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		f[i]=fa[i]=s[i]=0;
		sz[i]=1;
		e[i].clear();
	}
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		e[u].pb(v);
		e[v].pb(u);
	}
	dfs1(1);
	dfs2(1);
	for(int i=1;i<=n;i++)ans=(ans+f[i])%P;
	cout<<ans<<'\n';
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int taskid,T;
	cin>>taskid>>T;
//	for(int i=1;i<=1800;i++)if(i*inv(20)%P==549034400)cout<<"find "<<i<<'\n';
	while(T--)solve();
	return 0;
}

