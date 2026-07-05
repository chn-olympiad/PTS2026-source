#include<bits/stdc++.h>
#define LL int
#define rep(i,a,b,g) for(LL i=a;i<=b;i+=g)
#define rem(i,a,b,g) for(LL i=a;i>=b;i-=g)
#define repn(i,a,b,g) for(LL i=a;i<b;i+=g)
using namespace std;
LL n,m,s,t,ox,oy,r,a[100010],b[100010],oa,ob,rot;
LL f[10010][10010];
vector<LL>e[100010];
LL fa[100010][22],dep[100010];
struct mst
{
	LL sz,i;
}g[100010];
bool cmp(mst x,mst y)
{
	return x.sz>y.sz;
}
void dfs(LL u,LL fat)
{
	fa[u][0]=fat;
	dep[u]=dep[fat]+1;
	rep(i,1,20,1)
	{
		fa[u][i]=fa[fa[u][i-1]][i-1];
	}
	for(LL i:e[u])
	{
		if(i==fat)continue;
		dfs(i,u);
	}
}
LL LCA(LL x,LL y)
{
	if(dep[x]<dep[y])swap(x,y);
	rem(i,20,0,1)
	{
		if(dep[fa[x][i]]>=dep[y])
		{
			x=fa[x][i];
		}
	}
	if(x==y)return x;
	rem(i,20,0,1)
	{
		if(fa[x][i]!=fa[y][i])
		{
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
void dfs2(LL u,LL fat)
{
	fa[u][0]=fat;
	bool f=0;
	for(LL i:e[u])
	{
		if(i==fat)continue;
		f=1;
		dfs2(i,u);
	}
	if(!f)g[u].sz=1;
	LL tt=u;
	while(tt!=rot)
	{
		tt=fa[tt][0];
		g[tt].sz+=g[u].sz;
	}
	if(!f)g[u].sz=0;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>n;
	cin>>n;
	repn(i,1,n,1)
	{
		scanf("%d%d",&s,&t);
		e[s].push_back(t);
		e[t].push_back(s);
	}
	LL oo,le;
	rep(i,1,n,1)
	{
		rot=i;
		rep(j,1,n,1)
		{
			g[j].sz=0;
			g[j].i=j;
		}
		dfs2(i,0);
		sort(g+1,g+n+1,cmp);
		oo=0;
		le=1;
		rep(j,1,n,1)
		{
			if(g[j].sz!=g[j-1].sz)
			{
				oo+=le;
				le=1;
			}
			else le++;
			f[i][g[j].i]=oo;
		}
	}
	memset(fa,0,sizeof(fa));
	dfs(1,0);
	LL lca,u,su;
	cin>>m;
	while(m--)
	{
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		lca=LCA(s,t);
		oa=ob=su=0;
		if(ox)
		{
			u=s;
			while(u!=lca)
			{
				a[++oa]=u;
				u=fa[u][0];
			}
			u=t;
			while(u!=lca)
			{
				a[++oa]=u;
				u=fa[u][0];
			}
			a[++oa]=lca;
		}
		else
		{
			a[++oa]=s;
		}
		if(oy)
		{
			u=s;
			while(u!=lca)
			{
				b[++ob]=u;
				u=fa[u][0];
			}
			u=t;
			while(u!=lca)
			{
				b[++ob]=u;
				u=fa[u][0];
			}
			b[++ob]=lca;
		}
		else
		{
			b[++ob]=t;
		}
		rep(i,1,oa,1)
		{
			rep(j,1,ob,1)
			{
				if(f[a[i]][b[j]]<=r)su++;
			}
		}
		printf("%d\n",su);
	}
	return 0;
}
