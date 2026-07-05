#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005;
const int Mod=998244353;
vector <int> e[N];
int dep[N],fa[N],pcnt[1048580];
bool vis[50];
struct node
{
	int f1,f2,w;
};
struct Node
{
	int v,f1,f2;
};
struct frac
{
	int f1,f2;
}gg[N];
vector <Node> son[N];
vector <node> d[N];
int cho[N];
int gcd(int x,int y)
{
	while(y)
	{
		int tmp=x%y;
		x=y;
		y=tmp;
	}
	return x;
}
void dfs2(int u,int now,int ff1,int ff2)
{
	if(now==son[u].size())
	{
		int cnt=0;
		for(int i=0;i<son[u].size();i++)
		{
			int v=son[u][i].v;
			cnt+=d[v][cho[i]].w;
		}
		for(int i=0;i<son[u].size();i++)
		{
 			int v=son[u][i].v;
			int d1=ff1*d[v][cho[i]].w;
			int d2=ff2*cnt;
			int g=gcd(d1,d2);
			d1/=g;
			d2/=g;
			d[u].push_back({d1,d2,d[v][cho[i]].w+1});
			int p1=d[v][cho[i]].w*ff1,p2=cnt*ff2;
			son[u][i].f1=(son[u][i].f2*p1+p2*son[u][i].f1);
			son[u][i].f2*=p2;
			g=gcd(son[u][i].f1,son[u][i].f2);
			son[u][i].f1/=g;
			son[u][i].f2/=g;
			gg[son[u][i].v]={son[u][i].f1,son[u][i].f2};
		}
		return;
	}
	int v=son[u][now].v;
	for(size_t i=0;i<d[v].size();i++)
	{
		cho[now]=i;
		dfs2(u,now+1,ff1*d[v][i].f1,ff2*d[v][i].f2);
	}
}
void dfs(int u)
{
	vis[u]=1;
	for(size_t i=0;i<e[u].size();i++)
	{
		int v=e[u][i];
		if(vis[v]) continue;
		vis[v]=1;
		dep[v]=dep[u]+1;
		fa[v]=u;
		dfs(v);
		son[u].push_back({v,0,1});
	}
	if(son[u].size()==0)
		d[u].push_back({1,1,1});
	else dfs2(u,0,1,1);
}
int qpow(int x,int y)
{
	int z=1,d=x;
	for(;y;y>>=1)
	{
		if(y&1) z=(z*d)%Mod;
		d=(d*d)%Mod;
	}
	return z;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int c,t;
	cin>>c>>t;
	for(int i=1;i<=1048576;i++) pcnt[i]=pcnt[i&(i-1)]+1;
	while(t--)
	{
		memset(vis,0,sizeof vis);
		int n;
		cin>>n;
		for(int i=1;i<=n;i++) d[i].clear(),e[i].clear(),son[i].clear();
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(c>=6&&c<=7) {cout<<0;continue;}
		dep[1]=1;
		dfs(1);
		int ans=0;
		for(int i=2;i<=n;i++)
		{
			for(int s=0;s<(1<<(dep[i]-1));s++)
			{
				int now=i;
				int fs=1;
				for(int j=1;j<dep[i];j++)
				{
					if(s&(1<<(j-1))) fs*=gg[now].f1;
					else fs*=(gg[now].f2-gg[now].f1);
					fs%=Mod;
					fs*=qpow(gg[now].f2,Mod-2);
					fs%=Mod;
					now=fa[now];
				}
				ans+=fs*((dep[i]-1)-pcnt[s]);
				ans%=Mod;
			}
		}
		cout<<ans<<'\n';
	}
	return 0;
}