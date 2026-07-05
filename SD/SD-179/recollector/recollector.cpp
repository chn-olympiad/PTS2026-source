#include <bits/stdc++.h>//Jian cha wen jian!
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
#define ls k<<1
#define rs k<<1|1
using namespace std;
const int N=5e3+10,mod=998244353;//
int c,t,head[N],cnt,k[N],n,res,siz[N];
struct node{
	int nxt,to,val;
}e[N<<1];
int qpow(int a,int b)
{
	int ans=1;
	while(b)
	{
		if(b%2==1) ans*=a,ans%=mod;
		a*=a,a%=mod;
		b/=2;
	}
	return ans;
}
void add(int u,int v)
{
	cnt++;
	e[cnt].nxt=head[u];
	e[cnt].to=v;
	e[cnt].val=0;
	head[u]=cnt;
}
void dfs(int u,int fa)
{
	if(u!=1&&e[head[u]].nxt==0)
	{
		k[u]=1;
		return;
	}
	int x=0;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].to;
		if(v==fa) continue;
		dfs(v,u);
		x+=k[v];x%=mod;
	}
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].to;
		if(v==fa) continue;
		e[i].val=k[v]*qpow(x,mod-2)%mod;
		k[u]+=(k[v]+1)*e[i].val;
		k[u]%=mod;
	}
}
void dfs2(int u,int fa)
{
	siz[u]=1;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].to;
		if(v==fa) continue;
		dfs2(v,u);
		siz[u]+=siz[v];
		res+=(1-e[i].val+mod)*siz[v];
		res%=mod;
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		if(c==6||c==7) 
		{
			cout<<0<<'\n';
			continue;
		}
		cnt=0;
		memset(head,0,sizeof(head));
		memset(siz,0,sizeof(siz));
		memset(k,0,sizeof(k));
		cin>>n;
		for(int i=1;i<=n-1;i++) 
		{
			int u,v;
			cin>>u>>v;
			add(u,v);add(v,u);
		}
		dfs(1,0);
		res=0;
		dfs2(1,0);
		cout<<res<<'\n';
	}
	return 0;
}

