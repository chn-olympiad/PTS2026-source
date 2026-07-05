#include<bits/stdc++.h>
using namespace std;
int _c,n,m,_u,_v,s,t,ox,oy,r;
int pos=0,head[200001],father[100001];
vector<int>g[21];
struct edge
{
	int u,v,nxt;
}e[200001];
multiset<int,greater<int> >st[21];
void addedge(int u,int v)
{
	e[++pos]={u,v,head[u]};
	head[u]=pos;
}
void build(int u,int fa)
{
	father[u]=fa;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v==fa)
		{
			continue;
		}
		g[u].push_back(v);
		build(v,u);
	}
}
void pushup(int u,int stu)
{
	int fa=father[u];
	if(fa==-1)
	{
		return;
	}
	for(multiset<int,greater<int> >::iterator it=st[stu].begin();it!=st[stu].end();it++)
	{
		st[fa].insert((*it)+1);
	}
	pushup(fa,stu);
}
void solvea(int u)
{
	if((int)g[u].size()==0)
	{
		st[u].insert(0);
	}
	for(int i=0;i<(int)g[u].size();i++)
	{
		int v=g[u][i];
		solvea(v);
	}
	pushup(u,u);
	return;
}
void Init(int root)
{
	for(int i=1;i<=n;i++)
	{
		g[i].clear();
		st[i].clear();
	}
	build(root,-1);
	solvea(root);
	/*for(int i=1;i<=n;i++)
	{
		for(multiset<int,greater<int> >::iterator it=st[i].begin();it!=st[i].end();it++)
		{
			cout<<*it<<' ';
		}
		cout<<endl;
	}*/
}
int f(int x,int y)
{
	Init(x);
	int cnt=1;
	for(int z=1;z<=n;z++)
	{
		cnt+=(st[z]>st[y]);
	}
	return cnt;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>_c;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		cin>>_u>>_v;
		addedge(_u,_v);
		addedge(_v,_u);
	}
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		cin>>s>>t>>ox>>oy>>r;
		if(n<=10)
		{
			cout<<(f(s,t)<=r)<<endl;
		}
	}
	return 0;
}
