#include<bits/stdc++.h>
using namespace std;
const int mx=1e5;
int hd[mx+10];
struct noden
{
	int t,nx;
}edg[2*mx+10];
int ind[mx+10];
int dep[mx+10],fth[mx+10][20];
int lenn[2010],arr[2010][2010];
vector<int> g[2010];
int rk[2010],f[2010][2010];
void dfs(int u,int ff)
{
	int i,v;
	dep[u]=dep[ff]+1;
	fth[u][0]=ff;
	for(i=1;i<=19;++i) fth[u][i]=fth[fth[u][i-1]][i-1];
	for(i=hd[u];~i;i=edg[i].nx)
	{
		v=edg[i].t;
		if(v==ff) continue;
		dfs(v,u);
	}
	return;
}
int lcan(int u,int v)
{
	int i;
	if(dep[u]>dep[v]) swap(u,v);
	for(i=19;i>=0;--i)
		if(dep[fth[v][i]]>=dep[u]) v=fth[v][i];
	if(u==v) return u;
	for(i=19;i>=0;--i)
		if(fth[u][i]!=fth[v][i])
			{u=fth[u][i];v=fth[v][i];}
	return fth[u][0];
}
int dis(int u,int v)
{
	return dep[u]+dep[v]-2*dep[lcan(u,v)];
}
void dfsb(int u,int ff)
{
	int i,j,v;
	arr[u][0]=lenn[u]=0;
	for(i=hd[u];~i;i=edg[i].nx)
	{
		v=edg[i].t;
		if(v==ff) continue;
		dfsb(v,u);lenn[u]=max(lenn[u],lenn[v]+1);
		arr[u][++arr[u][0]]=v;
		for(j=1;j<=arr[v][0];++j)
			arr[u][++arr[u][0]]=arr[v][j];
	}
	return;
}
bool comp(const int &aa,const int &bb)
{
	int i;
	for(i=1;i<=arr[aa][0]&&i<=arr[bb][0];++i)
		if(rk[arr[aa][i]]!=rk[arr[bb][i]]) return rk[arr[aa][i]]<rk[arr[bb][i]];
	return arr[aa][0]>arr[bb][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int i,j,cases,n,m,x,y,ox,oy,r,rt;
	scanf("%d%d",&cases,&n);
	for(i=1;i<=n;++i) hd[i]=-1;
	for(i=1;i<=n-1;++i)
	{
		scanf("%d%d",&x,&y);
		edg[i].t=y;
		edg[i].nx=hd[x];
		hd[x]=i;
		edg[i+n].t=x;
		edg[i+n].nx=hd[y];
		hd[y]=i+n;
		++ind[x];++ind[y];
	}
	scanf("%d",&m);
	if(cases==1)
	{
		for(i=1;i<=n;++i) if(ind[i]==n-1) break;
		rt=i;
		while(m--)
		{
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
			if(x!=rt&&y!=rt)
			{
				if(x==y) puts("1");
				else if(!ox&&!oy) printf("%d\n",r>=3);
				else if(ox&&oy) printf("%d\n",3+4*(r>=2)+2*(r>=3));
				else printf("%d\n",1+(r>=2)+(r>=3));
			}
			else if(x==rt&&y==rt) puts("1");
			else
			{
				if(x!=rt) {swap(x,y);swap(ox,oy);}
				if(!ox&&!oy) printf("%d\n",r>=2);
				else if(ox&&oy) printf("%d\n",2+2*(r>=2));
				else printf("%d\n",1+(r>=2));
			}
		}
	}
	else if(cases==2)
	{
		dfs(1,0);
		while(m--)
		{
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
			if(!ox&&!oy) printf("%d\n",x==y);
			else if(ox&&oy) printf("%d\n",dis(x,y)+1);
			else puts("1");
		}
	}
	else if(cases>=5&&cases<=8)
	{
		for(i=1;i<=n;++i)
		{
			dfsb(i,0);
			for(j=0;j<=n-1;++j) g[j].clear();
			for(j=1;j<=n;++j) g[lenn[j]].push_back(j);
			r=n;
			for(j=0;j<=n-1;++j)
			{
				for(auto x:g[j])
					sort(arr[x]+1,arr[x]+1+arr[x][0],comp);
				sort(g[j].begin(),g[j].end(),comp);
				y=0;r-=g[j].size();
				for(auto x:g[j])
				{
					++r;
					if(y&&!comp(x,y)&&!comp(y,x)) rk[x]=rk[y];
					else rk[x]=r;
					y=x;
				}
				r-=g[j].size();
			}
			for(j=1;j<=n;++j) f[i][j]=rk[j];
		}
		while(m--)
		{
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
			printf("%d\n",f[x][y]<=r);
		}
	}
	else while(m--) puts("0");
	return 0;
}