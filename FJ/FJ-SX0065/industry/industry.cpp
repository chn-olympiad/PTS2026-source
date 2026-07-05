#include <bits/stdc++.h>
using namespace std;
const int MAXN=1e5+10;
int n;
struct node
{
	int to,nxt;
} edg[MAXN<<1];
int cnt,hea[MAXN],deg[MAXN];
void add(int u,int v)
{
	cnt++;
	edg[cnt].to=v;
	edg[cnt].nxt=hea[u];
	hea[u]=cnt;
}
int dep[MAXN],fa[MAXN][20];
void dfs(int u,int f)
{
	dep[u]=dep[f]+1; fa[u][0]=f;
	for(int i=1;i<18;i++)
		fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int i=hea[u];i;i=edg[i].nxt)
		if(edg[i].to!=f) dfs(edg[i].to,u);
}
int lca(int u,int v)
{
	if(dep[u]<dep[v]) swap(u,v);
	for(int i=17;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v]) u=fa[u][i];
	if(u==v) return u;
	for(int i=17;i>=0;i--)
		if(fa[u][i]!=fa[v][i])
			{ u=fa[u][i]; v=fa[v][i];}
	return fa[u][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int id; scanf("%d%d",&id,&n);
	for(int i=1;i<n;i++)
	{
		int u,v; scanf("%d%d",&u,&v);
		add(u,v); add(v,u);
		deg[u]++; deg[v]++;
	}
	if(id==1)
	{
		int rt=0;
		for(int i=1;i<=n;i++)
			if(deg[i]>1) { rt=i; break;}
		int m; scanf("%d",&m);
		while(m--)
		{
			int s,t,ox,oy,r; scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ox==0&&oy==0)
			{
				if(s==rt)
				{
					if(t==rt) printf("1\n");
					else if(r==1) printf("0\n");
					else printf("1\n");
				}
				else if(t==rt)
				{
					if(r==1) printf("0\n");
					else printf("1\n");
				}
				else
				{
					if(s==t) printf("1\n");
					else if(r<=2) printf("0\n");
					else printf("1\n");
				}
			}
			else if(ox==0&&oy==1)
			{
				if(s==rt)
				{
					if(t==rt) printf("1\n");
					else if(r==1) printf("1\n");
					else printf("2\n");
				}
				else if(t==rt)
				{
					if(r==1) printf("1\n");
					else printf("2\n");
				}
				else
				{
					if(s==t) printf("1\n");
					else if(r==1) printf("1\n");
					else if(r==2) printf("2\n");
					else printf("3\n");
				}
			}
			else if(ox==1&&oy==0)
			{
				if(s==rt)
				{
					if(t==rt) printf("1\n");
					else if(r==1) printf("1\n");
					else printf("2\n");
				}
				else if(t==rt)
				{
					if(r==1) printf("1\n");
					else printf("2\n");
				}
				else
				{
					if(s==t) printf("1\n");
					else if(r==1) printf("1\n");
					else if(r==2) printf("2\n");
					else printf("3\n");
				}
			}
			else
			{
				if(s==rt)
				{
					if(t==rt) printf("1\n");
					else if(r==1) printf("2\n");
					else printf("4\n");
				}
				else if(t==rt)
				{
					if(r==1) printf("2\n");
					else printf("4\n");
				}
				else
				{
					if(s==t) printf("1\n");
					else if(r==1) printf("3\n");
					else if(r==2) printf("7\n");
					else printf("9\n");
				}
			}
		}
		return 0;
	}
	if(id==2)
	{
		dfs(1,0);
		int m; scanf("%d",&m);
		while(m--)
		{
			int s,t,ox,oy,r; scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ox==0&&oy==0)
			{
				if(s==t) printf("1\n");
				else printf("0\n");
			}
			else if(ox==1&&oy==0) printf("1\n");
			else if(ox==0&&oy==1) printf("1\n");
			else printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
		}
		return 0;
	}
	return 0;
}
