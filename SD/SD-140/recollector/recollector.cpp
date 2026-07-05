#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N=1e6+5,inf=0x3f3f3f3f3f3f3f3f;
int mod=998244353;
int n,dep[N],f[N],son[N],sz[N],st[N],en[N],len[N],qu[N],he[N],ans=0;
vector<int> e[N];
int q_pow(int a,int b)
{
	int ans=1;
	while(b)
	{
		if(b%2==1) ans=ans*a%mod;
		a=a*a%mod;
		b/=2;
	}
	return ans%mod;
}
int ny(int x)
{
	return q_pow(x,mod-2);
}
void dfs1(int u,int fa)
{
	dep[u]=dep[fa]+1,sz[u]=1,f[u]=fa;
	for(auto it:e[u])
	{
		if(it==fa) continue;
		dfs1(it,u);
		sz[u]+=sz[it];
		if(sz[son[u]]<sz[it]) son[u]=it;
	}
}
void dfs2(int u,int t)
{
	st[u]=t;
	en[t]=u;
	if(!son[u]) return;
	dfs2(son[u],t);
	for(auto it:e[u])
	{
		if(it==f[u]) continue;
		if(it==son[u]) continue;
		dfs2(it,it);
	}
}
void suan(int u)
{
	int cnt=0;
	for(auto it:e[u])
	{
		if(it==f[u]) continue;
		suan(it);
		if(st[it]==st[u]&&st[it]!=u) cnt+=len[st[it]]-dep[u]+1;
		else cnt+=len[st[it]];
	}
	int ny_cnt=ny(cnt);
	for(auto it:e[u])
	{
		if(it==f[u]) continue;
		if(st[it]==st[u]&&st[it]!=u) qu[it]=(len[st[it]]-dep[u]+1)*ny(cnt)%mod;
		else qu[it]=len[st[it]]*ny(cnt)%mod;
		he[u]+=qu[it];
		he[u]%=mod;
	}
}
void sa(int u,int ac,int cnt)
{
	for(auto it:e[u])
	{
		if(it==f[u]) continue;
		if(sz[u]!=1) sa(it,ac*(he[u]-qu[it]+mod)%mod,cnt+1);
		sa(it,ac*qu[it]%mod,cnt);
	}
	ans+=ac*cnt%mod;
}
void solve()
{
	int n;
	scanf("%lld",&n);
	for(int i=1;i<=n;i++) e[i].clear();
	ans=0;
	memset(dep,0,sizeof(dep));
	memset(he,0,sizeof(he));
	bool p=1;
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%lld%lld",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
		if(v-u!=1) p=0;
	}
	if(p)
	{
		cout<<0<<'\n';
		return ;
	}
	dfs1(1,-1);
	dfs2(1,1);
	for(int i=1;i<=n;i++)
	{
		len[st[i]]=dep[en[st[i]]]-dep[st[i]];
		if(en[st[i]]==st[i]) len[st[i]]=1;
	}
	suan(1);
	sa(1,1,0);
	cout<<ans%mod<<'\n';
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	scanf("%lld%lld",&c,&t);
	while(t--)
	{
		solve();
	}
	return 0;
}
