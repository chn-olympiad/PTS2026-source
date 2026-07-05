#include<iostream>
#include<cstdio>
#include<algorithm>
#include<bitset>
#include<vector>
#include<climits>
using namespace	std;
#define ll long long
#define rnt register int
#define gr getchar
#define pr putchar
#define N 500005
#define M 998244353
inline ll read()
{
	int f=1;
	ll x=0;
	char ch=gr();
	while (ch<'0' || ch>'9') ch=='-'?f=-1,ch=gr():ch=gr();
	while (ch>='0' && ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=gr();
	return x*f;
}
struct edge
{
	int v,next;
}e[N<<1];
int head[N],cnt;
inline void tdd(int u,int v)
{
	e[++cnt]={v,head[u]},head[u]=cnt;
	e[++cnt]={u,head[v]},head[v]=cnt;
}
ll qm(ll a,int b,ll ans=1)
{
	while (b)
	{
		if (b&1) (ans*=a)%=M;
		(a*=a)%=M,b>>=1;
	}
	return ans;
}
int n;
ll ans;
int fa[N],id[N],sz[N],son[N],deep[N];
vector<int> ve[N];
void dfs(int u,int f)
{
	fa[u]=f,deep[u]=deep[f]+1;
	for (rnt i=head[u];i;i=e[i].next)
	{
		int v=e[i].v;
		if (v==f) continue;
		dfs(v,u),ve[u].emplace_back(v);
	}
}
void dfs2(int u,int f,int num,ll p)
{
	if (u!=1 && son[fa[u]]!=u) num++;
//	cout<<u<<" "<<son[u]<<" "<<num<<" "<<p<<"\n";
	for (rnt i=head[u];i;i=e[i].next)
	{
		int v=e[i].v;
		if (v==f) continue;
		dfs2(v,u,num,p);
	}
	(ans+=num*p%M)%=M;
	
}
void find(int u,ll p,int sum=0)
{
	if (u==n+1)
	{
		dfs2(1,0,0,p);
		return;
	}
	int x=id[u];
	if (ve[x].empty()) sz[x]=1,find(u+1,p);
	else
	{
		for (auto y:ve[x]) sum+=sz[y];
		for (auto y:ve[x]) 
		{
			son[x]=y,sz[x]=sz[y]+1;
			find(u+1,p*sz[y]%M*qm(sum,M-2)%M);
		}
	}
		
			
	
}
inline bool cmp(int a,int b)
{
	return deep[a]>deep[b];
}
void work()
{
	n=read(),ans=cnt=0;
	for (rnt i=1,u,v;i<n;i++) u=read(),v=read(),tdd(u,v);
	for (rnt i=1;i<=n;i++) id[i]=i;
	dfs(1,0),sort(id+1,id+n+1,cmp),find(1,1),cout<<ans<<"\n";
	for (rnt i=1;i<=n;i++) ve[i].clear(),sz[i]=head[i]=0;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=read(),t=read();
	while (t--) work();
	return 0;
}
/*
freopen("xx.txt","r",stdin);
freopen("xxx.txt","w",stdout);
*/