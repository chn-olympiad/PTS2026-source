#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define ir(i,a,b) for(int i=b;i>=a;i--)
#define re return
using namespace std;
const int maxn=5e3+114,P=998244353;
int c,T;
int n;
vector<int> G[maxn];
ll dfn[maxn],tot,idfn[maxn],siz[maxn],e[maxn],f[maxn];
ll ans=0;
ll qpow(ll a,ll b)
{
	ll res=1,bas=a;
	while(b)
	{
		if(b&1) res=res*bas%P;
		bas=bas*bas%P;
		b/=2;
	}
	re res;
}
ll inv(ll a)
{
	re qpow(a,P-2);
}
void dfsn(int u,int fa)
{
	dfn[++tot]=u;
	idfn[u]=tot;
	siz[u]=1;
	for(auto v:G[u])
	{
		if(fa==v) continue;
		dfsn(v,u);
		siz[u]+=siz[v];
	}
}
void dfs(int u,int fa)
{
	ll es=0;bool flag=0;
	for(auto v:G[u]) 
	{
		if(fa==v) continue;
		dfs(v,u);
		es=(es+e[v])%P;
		e[u]=(e[u]+e[v]*e[v]%P)%P;
		flag=1;
	}
	es=inv(es);
	e[u]=e[u]*es%P;
	e[u]=(e[u]+1)%P;
	for(auto v:G[u]) 
	{
		if(fa==v) continue;
		ans=(ans+(1+P-e[v]*es%P)%P%P*siz[v]%P)%P;
	}
}
void solve()
{
	tot=0;
	cin>>n;
	rep(i,1,n) G[i].clear(),e[i]=0;
	rep(i,1,n-1)
	{
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	ans=0;
	dfsn(1,0);
	dfs(1,0);
	cout<<ans<<endl;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cout.tie(0)->sync_with_stdio(0);
	cin>>c>>T;
	while(T--)
	{
		solve();
	}
}
