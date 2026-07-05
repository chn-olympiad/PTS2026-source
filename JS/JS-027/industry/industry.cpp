#include <bits/stdc++.h>
using namespace std;
int tid,n,m;
vector<int> e[100020];
vector<int> vec[100020];
int cmp(int x,int y)
{
	if(vec[x].empty() && vec[y].empty()) return 0;
	if(vec[x].empty()) return -1;
	if(vec[y].empty()) return 1;
	int X=vec[x].size(),Y=vec[y].size();
	for(int i=0;i<min(X,Y);i++)
	{
		int res=cmp(vec[x][i],vec[y][i]);
		if(res==1) return 1;
		if(res==-1) return -1;
	}
	if(X>Y) return 1;
	if(X<Y) return -1;
	return 0;
}
bool cmp2(int x,int y){return cmp(x,y)==1;}
void dfs1(int x,int f)
{
	for(int v:e[x])
	{
		if(v==f) continue;
		dfs1(v,x);
		vec[x].push_back(v);
		for(int i:vec[v]) vec[x].push_back(i);
	}
	sort(vec[x].begin(),vec[x].end(),cmp2);
}
int calc(int x,int y)
{
	if(x==y) return 1;
	for(int i=1;i<=n;i++) vec[i].clear();
	dfs1(x,0);
	int ret=2;
	for(int v:vec[x]) if(cmp2(v,y)) ret++;
	return ret;
}
namespace Sub1
{
	int rt;
	int calc2(int x,int y)
	{
		if(x==y) return 1;
		if(x==rt) return 2;
		if(y==rt) return 2;
		return 3;
	}
	void solve()
	{
		rt=1;
		for(int i=1;i<=n;i++) if((int)e[i].size()>1) rt=i;
		cin>>m;
		for(int i=1,x,y,o1,o2,v;i<=m;i++)
		{
			scanf("%d%d%d%d%d",&x,&y,&o1,&o2,&v);
			vector<int> X,Y;
			if(o1==0 || x==y) X={x};
			else if(x==rt || y==rt) X={x,y};
			else X={x,y,rt};
			if(o2==0 || x==y) Y={y};
			else if(x==rt || y==rt) Y={x,y};
			else Y={x,y,rt};
			int ret=0;
			for(int i:X) for(int j:Y) if(calc2(i,j)<=v) ret++;
			printf("%d\n",ret);
		}
	}
}
namespace Sub2
{
	int fa[100020];
	int dep[100020];
	int sz[100020];
	int son[100020];
	void dfs2(int x,int f)
	{
		fa[x]=f;
		sz[x]=1;
		dep[x]=dep[f]+1;
		for(int v:e[x])
		{
			if(v==f) continue;
			dfs2(v,x);
			sz[x]+=sz[v];
			if(sz[v]>sz[son[x]]) son[x]=v;
		}
	}
	int top[100020];
	void dfs3(int x,int f,int tp)
	{
		top[x]=tp;
		if(son[x]) dfs3(son[x],x,tp);
		for(int v:e[x])
		{
			if(v==f || v==son[x]) continue;
			dfs3(v,x,v);
		}
	}
	inline int getlca(int x,int y)
	{
		while(top[x]^top[y])
		{
			if(dep[top[x]]<dep[top[y]]) swap(x,y);
			x=fa[top[x]];
		}
		return dep[x]<dep[y]?x:y;
	}
	inline int getdis(int x,int y){return dep[x]+dep[y]-2*dep[getlca(x,y)];}
	void solve()
	{
		dfs2(1,0);
		dfs3(1,0,1);
		cin>>m;
		for(int i=1,x,y,o1,o2,v;i<=m;i++)
		{
			scanf("%d%d%d%d%d",&x,&y,&o1,&o2,&v);
			if(o1==0 && o2==0)
			{
				if(x==y) printf("1\n");
				else printf("0\n");
			}
			else if(o1==1 && o2==1) printf("%d\n",getdis(x,y)+1);
			else printf("1\n");
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>tid>>n;
	for(int i=1,x,y;i<n;i++)
	{
		scanf("%d%d",&x,&y);
		e[x].push_back(y);
		e[y].push_back(x);
	}
	if(tid==1)
	{
		Sub1::solve();
		return 0;
	}
	if(tid==2)
	{
		Sub2::solve();
		return 0;
	}
	cin>>m;
	for(int i=1,x,y,o1,o2,v;i<=m;i++)
	{
		scanf("%d%d%d%d%d",&x,&y,&o1,&o2,&v);
		if(calc(x,y)<=v) printf("1\n");
		else printf("0\n");
	}
}
