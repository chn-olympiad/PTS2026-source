/*
这次省选体验了就行了吧，两天心态都得炸一炸
第一天一个期望两个类似构造和 ad-hoc 一样的东西 
第二天两个交互不知道在干什么
T1 还真是第一次做到和 mex 挂钩的交互 
T2 到是和之前有一个题挺像的，当时也没改出来 
T3 估计是什么树上的数据结构，
但是一眼上去就不想看题了，
出题人是什么心态能写出这么屎的题面的啊 
T3 读题给我心态读爆了，Day2 期望得分 25+8+T3 
第一次考六道题拼起来一百多还行了吧 
两天已经写了 >10kb 的代码了
要是 D 类线在 100+-eps就好了哈哈 
*/
/*
写了一万年，拿了4分 
12 分钟打了 LCA，又拿4分 
最后8分没调出来，啊啊啊啊啊 
*/
#include<bits/stdc++.h>
using namespace std;
const int N=100010;
struct edge
{
	int v,net;
}e[N<<1];
int head[N],tot;
void addedge(int u,int v)
{
	tot++;
	e[tot].v=v;
	e[tot].net=head[u];
	head[u]=tot;
}
struct query
{
	int s,t,ox,oy,r,id;
}q;
int d[N];
int sid,n,m;
int maxn,maxi;
namespace sub_A
{
	void solve()
	{
		int fr=1;
		int se=2;
		int th=n+2;
		for(int i=1;i<=m;i++)
		{
			cin>>q.s>>q.t>>q.ox>>q.oy>>q.r;
			int ans=0;
			if(q.s==q.t)
			{
				ans=1;
			}
			else if(q.s==maxi||q.t==maxi)
			{
				fr=1;
				se=2;
				th=n+2;
				if(!q.ox&&q.oy)
				{
					swap(q.ox,q.oy);
					swap(q.s,q.t);
				}
				if(q.ox)
				{
					if(q.oy)//左动右动 
					{
						ans+=2*(q.r>=fr);
						ans+=2*(q.r>=se);
					}
					else//左动右定 
					{
						ans+=(q.r>=fr);
						ans+=(q.r>=se);
					}
				}
				else//都是定的 
				{
					ans+=(q.r>=se);
				}
			}
			else
			{
				fr=1;
				se=2;
				th=3;
				if(!q.ox&&q.oy)
				{
					swap(q.ox,q.oy);
					swap(q.s,q.t);
				}
				if(q.ox)
				{
					if(q.oy)//左动右动 
					{
						ans+=3*(q.r>=fr);
						ans+=4*(q.r>=se);
						ans+=2*(q.r>=th);
					}
					else//左动右定 
					{
						ans+=(q.r>=fr);
						ans+=(q.r>=se);
						ans+=(q.r>=th);
					}
				}
				else//都是定的 
				{
					ans+=(q.r>=th);
				}
			}
			cout<<ans<<'\n';
		}
		return;
	}
}
int dep[N];
int fa[N][23];
namespace sub_B
{
	void dfs(int u,int f)
	{
		fa[u][0]=f;
		dep[u]=dep[f]+1;
		for(int i=head[u];i;i=e[i].net)
		{
			if(e[i].v==f)
			{
				continue;
			}
			dfs(e[i].v,u);
		}
	}
	void init()
	{
		for(int i=1;i<=20;i++)
		{
			for(int j=1;j<=n;j++)
			{
				fa[j][i]=fa[fa[j][i-1]][i-1];
			}
		}
	}
	int LCA(int u,int v)
	{
		if(dep[u]<dep[v])
		{
			swap(u,v);
		}
		for(int i=20;i>=0;i--)
		{
			if(dep[fa[u][i]]>=dep[v])
			{
				u=fa[u][i];
			}
		}
		if(u==v) return u;
		for(int i=20;i>=0;i--)
		{
			if(fa[u][i]!=fa[v][i])
			{
				u=fa[u][i];
				v=fa[v][i];
			}
		}
		return fa[u][0];
	}
	void solve()
	{
		dfs(1,1);
		init();
		for(int i=1;i<=m;i++)
		{
			cin>>q.s>>q.t>>q.ox>>q.oy>>q.r;
			if(q.s==q.t)
			{
				cout<<1<<'\n';
				continue;
			}
			if(q.ox^q.oy)
			{
				cout<<1<<'\n';
				continue;
			}
			if(q.ox==1)
			{
				int lca=LCA(q.s,q.t);
				int sum=dep[q.s]+dep[q.t]-2*dep[lca]+1;
				cout<<sum<<'\n';
			}
			else
			{
				cout<<0<<'\n';
			}
		}
	}
}
namespace sub_C
{
	void dfs(int u,int f)
	{
		fa[u][0]=f;
		dep[u]=dep[f]+1;
		for(int i=head[u];i;i=e[i].net)
		{
			if(e[i].v==f)
			{
				continue;
			}
			dfs(e[i].v,u);
		}
	}
	void init()
	{
		for(int i=1;i<=20;i++)
		{
			for(int j=1;j<=n;j++)
			{
				fa[j][i]=fa[fa[j][i-1]][i-1];
			}
		}
	}
	int LCA(int u,int v)
	{
		if(dep[u]<dep[v])
		{
			swap(u,v);
		}
		for(int i=20;i>=0;i--)
		{
			if(dep[fa[u][i]]>=dep[v])
			{
				u=fa[u][i];
			}
		}
		if(u==v) return u;
		for(int i=20;i>=0;i--)
		{
			if(fa[u][i]!=fa[v][i])
			{
				u=fa[u][i];
				v=fa[v][i];
			}
		}
		return fa[u][0];
	}
	void solve()
	{
		dfs(1,1);
		init();
		for(int i=1;i<=m;i++)
		{
			cin>>q.s>>q.t>>q.ox>>q.oy>>q.r;
			if(q.s==q.t)
			{
				cout<<1<<'\n';
				continue;
			}
			int lca=LCA(q.s,q.t);
			int sum=dep[q.s]+dep[q.t]-2*dep[lca]+1;
			if(sum<=2)
			{
				cout<<1<<'\n';
			}
			else
			{
				cout<<0<<'\n';
			}
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>sid>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		addedge(u,v);
		addedge(v,u);
		d[u]++;
		d[v]++;
		if(d[u]>maxn)
		{
			maxn=d[u];
			maxi=u;
		}
		if(d[v]>maxn)
		{
			maxn=d[v];
			maxi=v;
		}
	}
	cin>>m;
	if(maxn==n-1)
	{
		sub_A::solve();
		return 0;
	}
	if(sid<=2)
	{
		sub_B::solve();
		return 0;
	}
	sub_C::solve();
	return 0;
}