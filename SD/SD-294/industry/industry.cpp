#include<bits/stdc++.h>
#define LOCAL 
using namespace std;
const int N=1e5+10;
int rd()
{
	int s=0,g=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')g=-1;c=getchar();}
	while(isdigit(c)){s=(s<<3)+(s<<1)+(c-'0');c=getchar();}
	return s*g;
}
void wt(int x)
{
	if(x<0){x=-x;putchar('-');}
	if(x>9){wt(x/10);}
	putchar(x%10+'0');
	return ;
}
int c;
int n,m;
int deg[N];
int dep[N],fa[N][21];
int head[N],tot;
struct Edge
{
	int to,nxt;
}e[N<<1];
void add_Edge(int u,int v)
{
	e[++tot].nxt=head[u];
	e[tot].to=v;
	head[u]=tot;
}
void dfs(int u,int f)
{
	fa[u][0]=f;
	dep[u]=dep[f]+1;
	for(int i=1;i<=20;i++)
	{
		fa[u][i]=fa[fa[u][i-1]][i-1];
	}
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].to;
		if(v==f)continue;
		dfs(v,u);
	}
}
int LCA(int x,int y)
{
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--)
	{
		if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
	}
	if(x==y)return x;
	for(int i=20;i>=0;i--)
	{
		if(fa[x][i]!=fa[y][i])
		{
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
int main()
{
	#ifdef LOCAL
		freopen("industry.in","r",stdin);
		freopen("industry.out","w",stdout);
	#endif
	c=rd();
	n=rd();
	for(int i=1;i<n;i++)
	{
		int u=rd(),v=rd();
		add_Edge(u,v);
		add_Edge(v,u);
		deg[u]++;
		deg[v]++;
	}
	m=rd();
	if(c==1)
	{
		int rt=0;
		for(int i=1;i<=n;i++)
		{
			if(deg[i]==n-1)
			{
				rt=i;
				break;
			}
		}
		for(int i=1;i<=m;i++)
		{
			int s=rd(),t=rd(),ox=rd(),oy=rd(),r=rd();
			int ans=0;
			if(s==t)
			{
				ans=(1<=r);
			}
			else
			{
				if(ox==0&&oy==0)
				{
					if(s==rt)
					{
						ans=(2<=r);
					}
					else if(t==rt)
					{
						ans=(2<=r);
					}
					else
					{
						ans=(3<=r);
					}
				}
				else if(ox==0&&oy==1)
				{
					if(s==rt)
					{
						ans=(1<=r)+(2<=r);
					}
					else if(t==rt)
					{
						ans=(1<=r)+(2<=r);
					}
					else
					{
						ans=(1<=r)+(2<=r)+(3<=r);
					}
				}
				else if(ox==1&&oy==0)
				{
					if(s==rt)
					{
						ans=(1<=r)+(2<=r);
					}
					else if(t==rt)
					{
						ans=(1<=r)+(2<=r); 
					}
					else
					{
						ans=(1<=r)+(2<=r)+(3<=r); 
					}
				}
				else
				{
					if(s==rt)
					{
						ans=(1<=r)*2+(2<=r)*2;
					}
					else if(t==rt)
					{
						ans=(1<=r)*2+(2<=r)*2; 
					}
					else
					{
						ans=(1<=r)*3+(2<=r)*4+(3<=r)*2;
					}
				}
			}
			wt(ans),puts("");
		}
	}
	else
	{
		dfs(1,0);
		for(int i=1;i<=m;i++)
		{
			int s=rd(),t=rd(),ox=rd(),oy=rd(),r=rd();
			int ans=0;
			if(ox==1&&oy==1)
			{
				int lca=LCA(s,t);
				ans=dep[s]+dep[t]-2*dep[lca]+1;
			}
			else if(ox==0&&oy==0)
			{
				if(s==t)ans=1;
				else ans=0;
			}
			else
			{
				ans=1;
			}
			wt(ans),puts("");
		}
	}
	#ifdef LOCAL
		fclose(stdin);
		fclose(stdout);
	#endif
	return 0;
} 
