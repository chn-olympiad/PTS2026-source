#include<bits/stdc++.h>
using namespace std;
int read()
{
	int s=0,f=1;
	char ch=getchar();
	while(!isdigit(ch))
	{
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)) s=s*10+ch-'0',ch=getchar();
	return s*f;
}
void write(long long x)
{
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0');
}
vector<int> g[100005];
int f[100005][20],dep[100005];
void dfs(int p)
{
	dep[p]=dep[f[p][0]]+1;
	for(int i=1;i<20;i++)
		f[p][i]=f[f[p][i-1]][i-1];
	for(int i=0;i<(int)g[p].size();i++)
		if(g[p][i]!=f[p][0]) f[g[p][i]][0]=p,dfs(g[p][i]);
}
int lca(int u,int v)
{
	if(u==v) return u;
	if(dep[u]<dep[v]) swap(u,v);
	for(int i=19;i>=0;i--)
		if(dep[u]-(1<<i)>=dep[v]) u=f[u][i];
	if(u==v) return u;
	for(int i=19;i>=0;i--)
		if(f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
	return f[u][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	int c=read();
	if(c==1)
	{
		int n=read(),preu=-1,prev=-1,x;
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			if(u==preu || v==preu) x=preu;
			if(u==prev || v==prev) x=prev;
			preu=u,prev=v;
		}
		int m=read();
		while(m--)
		{
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			if(r==1)
			{
				if(ox && oy)
				{
					if(s==x && t==x) puts("1");
					else if(s==x || t==x) puts("2");
					else puts("3");
				}
				else puts("1");
			}
			else if(r==2)
			{
				if(ox && oy)
				{
					if(s==x && t==x) puts("1");
					else if(s==x || t==x) puts("4");
					else puts("7");
				}
				else if(ox || oy)
				{
					if(s==x && t==x) puts("1");
					else puts("2");			
				}
				else
				{
					if(s!=x && t!=x && s!=t) puts("0");
					else puts("1");
				}
			}
			else
			{
				if(ox && oy)
				{
					if(s==x && t==x) puts("1");
					else if(s==x || t==x) puts("4");
					else puts("9");
				}
				else if(ox || oy)
				{
					if(s==x && t==x) puts("1");
					else if(s==x || t==x) puts("2");
					else puts("3");
				}
				else puts("1");
			}
		}
	}
	else if(c==2)
	{
		int n=read();
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1);
		int m=read();
		while(m--)
		{
			int s=read(),t=read(),ox=read(),oy=read();read();
			if(ox && oy)
			{
				int l=lca(s,t);
				l=dep[s]+dep[t]-2*dep[l]+1;
				write((long long)l*l);
				putchar('\n');
			}
			else if(ox || oy || s==t) puts("1");
			else puts("0");
		}
	}
	return 0;
}
