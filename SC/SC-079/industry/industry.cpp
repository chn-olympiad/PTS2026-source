#include<bits/stdc++.h>
using namespace std;

inline int read()
{
	int x=0,fu=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')fu=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*fu;
}
void write(int x)
{
	if(x<0)	putchar('-'),x=-x;
	if(x<10){putchar(x+'0');return;}
	write(x/10);putchar(x%10+'0');
}
const int N=1e5+10;

int n,m;
vector<int>ed[N];


namespace case1
{
	static int sum[N];
	void solve()
	{
		n=read();
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			ed[u].push_back(v),ed[v].push_back(u);
			sum[u]++,sum[v]++;
		}
		int root=1;
		while(sum[root]==1)	root++;
		m=read();
		while(m--)
		{
			int s=read(),t=read(),o1=read(),o2=read(),r=read();
			if(s==t)	puts("1");
			else if(o1==0&&o2==0)
			{
				if(s==root||t==root)
				{
					if(r<=1)	puts("0");
					else	puts("1");
				}
				else
				{
					if(r<=2)	puts("0");
					else	puts("1");
				}
			}
			else if(o1^o2==1)
			{
				if(s==root||t==root)
				{
					write(min(r,2));
					puts("");
				}
				else
				{
					write(min(r,3));
					puts("");
				}
			}
			else
			{
				if(s==root||t==root)
				{
					if(r==1)	puts("2");
					else	puts("4");
				}
				else
				{
					if(r==1)	puts("3");
					else if(r==2)	puts("7");
					else	puts("9");
				}
			}
		}
	}
}
namespace case2
{
	static int dep[N],siz[N],fa[N],son[N];
	void dfs1(int u,int fath)
	{
		dep[u]=dep[fath]+1,fa[u]=fath,siz[u]=1;
		for(int v:ed[u])
		{
			if(v==fath)	continue;
			dfs1(v,u);
			siz[u]+=siz[v];
			if(siz[son[u]]<siz[v])	son[u]=v;
		}
	}
	static int top[N];
	void dfs2(int u,int t)
	{
		top[u]=t;
		if(!son[u])	return;
		dfs2(son[u],t);
		for(int v:ed[u])
		{
			if(v==fa[u]||v==son[u])	continue;
			dfs2(v,v);
		}
	}
	int lca(int x,int y)
	{
		while(top[x]!=top[y])
		{
			if(dep[top[x]]<dep[top[y]])	swap(x,y);
			x=fa[top[x]];
		}
		if(dep[x]>dep[y])	swap(x,y);
		return x;
	}
	void solve()
	{
		n=read();
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			ed[u].push_back(v),ed[v].push_back(u);
		}
		dfs1(1,0),dfs2(1,1);
		m=read();
		while(m--)
		{
			int s=read(),t=read(),o1=read(),o2=read(),r=read();
			if(o1==0&&o2==0)
			{
				if(s!=t)	puts("0");
				else	puts("1");
			}
			else if(o1==1&&o2==1)
			{
				int anc=lca(s,t);
				write(dep[s]+dep[t]-dep[anc]-dep[fa[anc]]),puts("");
			}
			else	puts("1");
		}
	}
}
namespace case3
{
	static int dep[N],fa[N],mx[N],fro[N];
	void dfs(int u,int fath)
	{
		dep[u]=dep[fath]+1,fa[u]=fath;
		mx[u]=dep[u],fro[u]=1;
		for(int v:ed[u])
		{
			if(v==fath)	continue;
			dfs(v,u);
			mx[u]=max(mx[u],fro[v]+1);
			fro[u]=max(fro[u],fro[v]+1);
		}
	}
	void solve()
	{
		n=read();
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			ed[u].push_back(v),ed[v].push_back(u);
		}
		m=read();
		dfs(1,0);
		while(m--)
		{
			int s=read(),t=read(),o1=read(),o2=read(),r=read();
			if(fa[s]!=t&&fa[t]!=s)
			{
				puts("0");
				continue;
			}
			if(fa[s]==t&&mx[s]!=dep[s])
			{
				puts("0");
				continue;
			}
			if(fa[t]==s&&mx[s]!=fro[t]+1)
			{
				puts("0");
				continue;
			}
			puts("1");
		}
	}
}
namespace case4
{
	int tot;
	vector<int>vec[N];
	vector<int>dt,rk;
	static int ans[N],mx[N];
	void dfs(int u,int fa)
	{
		for(int v:ed[u])
		{
			if(v==fa)	continue;
			dfs(v,u);
			vec[u].push_back(mx[v]+1);
		}
		sort(vec[u].begin(),vec[u].end());
		reverse(vec[u].begin(),vec[u].end());
	}
	int check(int x,int y)
	{
		int len1=vec[x].size(),len2=vec[y].size();
		for(int i=0;i<min(len1,len2);i++)
		{
			if(vec[x][i]>vec[y][i])	return 1;
			if(vec[x][i]<vec[y][i])	return -1;
		}
		if(len1>len2)	return 1;
		if(len1<len2)	return -1;
		return 0;
	}
	void sol()
	{
		while(1)
		{
			bool flag=true;
			for(int v:dt)
			{
				if(ans[v])	continue;
				flag=false;
				if(rk.empty())	rk.push_back(v);
				else
				{
					int op=check(v,rk.front());
					if(op==1)
					{
						rk.clear();
						rk.push_back(v);
					}
					else if(op==0)	rk.push_back(v);
				}
			}
			if(flag)	break;
			for(int x:rk)
				ans[x]=tot;
			tot+=rk.size();
			rk.clear();
		}
	}
	void solve()
	{
		n=read();
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			ed[u].push_back(v),ed[v].push_back(u);
		}
		m=read();
		for(int i=1;i<=n;i++)
		{
			int s=read(),t=read(),o1=read(),o2=read(),r=read();
			dfs(s,0);
			ans[s]=1;
			tot=2;
			for(int i=1;i<=n;i++)
				if(i!=s)	dt.push_back(i);
			sol();
			if(ans[t]<=r)	puts("1");
			else	puts("0");
		}
	}
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c=read();
	if(c==1)	case1::solve();
	else if(c==2)	case2::solve();
	else if(c<=4)	case3::solve();
	else if(c<=8)	case4::solve();
	return 0;
}