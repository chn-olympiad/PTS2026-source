#include <bits/stdc++.h>
using namespace std;
vector<int> G[100010];
int revrk[100010],rk[100010],fa[100010];
map<pair<int,int>,int> mp,eq;
struct node
{
	vector<int> a;
	int id;
}nd[100010];
int cmp(node x,node y)
{
	if(mp[{x.id,y.id}]) return mp[{x.id,y.id}];
	if(eq[{x.id,y.id}]) return 0;
	for(int i=0;i<min(x.a.size(),y.a.size());i++)
	{
		int c=cmp(nd[x.a[i]],nd[y.a[i]]);
		if(c>0) return mp[{x.id,y.id}]=1;
		else if(c<0) return mp[{x.id,y.id}]=-1;
	}
	if(x.a.size()==y.a.size()) eq[{x.id,y.id}]=1;
	return mp[{x.id,y.id}]=(x.a.size()>y.a.size()?1:(x.a.size()==y.a.size()?0:-1));
}
int cmp2(node x,node y)
{
	return cmp(x,y)==1;
}
int dep[100010],son[100010],sz[100010],dfn[100010];
void dfs(int u,int f)
{
	dep[u]=dep[f]+1;
	fa[u]=f;
	for(auto v:G[u])
	{
		if(v!=f)
		{
			dfs(v,u);
			sz[u]+=sz[v];
			if(sz[v]>sz[son[u]]) son[u]=v;
			nd[u].a.push_back(v);
		}
	}
	sz[u]++;
	nd[u].id=u;
}
int dfncnt=0,top[100010];
void dfs2(int u,int t)
{
	dfn[u]=++dfncnt;
	top[u]=t;
	if(son[u]) dfs2(son[u],t);
	for(auto v:G[u]) if(v!=fa[u]&&v!=son[u]) dfs2(v,v);
}
struct query
{
	int s,t,ox,oy,r,id;
}qry[100010];
int ans[100010],n,tr[100010];
void upd(int k,int c)
{
	while(k<=n)
	{
		tr[k]+=c;
		k+=k&-k;
	}
}
int qnode(int k)
{
	int ret=0;
	while(k)
	{
		ret+=tr[k];
		k-=k&-k;
	}
	return ret;
}
int lca(int u,int v)
{
	while(top[u]!=top[v])
	{
		if(dep[top[u]]<dep[top[v]]) swap(u,v);
		u=fa[top[u]];
	}
	if(dep[u]<dep[v]) return u;
	return v;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	dfs(1,0);
	sort(nd+1,nd+n+1,cmp2);
	int now=1;
	for(int i=1;i<=n;i++)
	{
		if(i>1&&!eq[{nd[i].id,nd[i-1].id}]) now++;
		rk[nd[i].id]=now;
	}
	for(int i=1;i<=n;i++) cout<<rk[i]<<'\n';
	int m;
	cin>>m;
	for(int i=1;i<=m;i++) cin>>qry[i].s>>qry[i].t>>qry[i].ox>>qry[i].oy>>qry[i].r,qry[i].id=i;
	sort(qry+1,qry+m+1,[](query i,query j){return i.r<j.r;});
	int pt=1;
	for(int i=1;i<=m;i++)
	{
		int s=qry[i].s,t=qry[i].t,ox=qry[i].ox,oy=qry[i].oy,r=qry[i].r,id=qry[i].id;
		while(pt<n&&rk[nd[pt].id]<=r) upd(nd[pt].id,1),pt++;
		if(ox==0)
		{
			if(oy==0)
			{
				if(lca(s,t)==t)
				{
					if(dep[s]-dep[t]+1<=r) ans[id]=1;
					else ans[id]=0;
				}
				else
				{
					int nt=lca(s,t);
					int ov=0;
					while(nt) ov+=rk[nt]>=rk[t],nt=fa[nt];
					ans[id]=ov+rk[t]<=r;
				}
			}
			else
			{
				
			}
		}
		else
		{
			if(oy==0)
			{
				
			}
			else
			{
				
			}
		}
	}
	for(int i=1;i<=m;i++) cout<<ans[i]<<'\n';
}
