#include<bits/stdc++.h>
using namespace std;
#define N 100005
int n,deg[N],xent,fa[N][30],d[N],ans[2005][2005];
vector<int> edge[N];
void dfs(int u)
{
	d[u]=d[fa[u][0]]+1;
	for(int i=1;fa[u][i-1];++i) fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int v:edge[u]) if(v!=fa[u][0])
	{
		fa[v][0]=u;
		dfs(v);
	}
}
int lg[N];
void init()
{
	for(int i=2;i<N;++i) lg[i]=lg[i>>1]+1;
}
int lca(int u,int v)
{
	if(d[u]<d[v]) swap(u,v);
	while(d[u]>d[v]) u=fa[u][lg[d[u]-d[v]]];
	if(u==v) return u;
	for(int i=lg[d[u]];i>=0;--i) if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	cin>>n;
	int u,v,m,s,t,r;
	bool o1,o2;
	for(int i=1;i<n;++i)
	{
		cin>>u>>v;
		edge[u].push_back(v);
		edge[v].push_back(u);
		deg[u]++,deg[v]++;
		if(c==1&&deg[u]>1) xent=u;
		else if(c==1&&deg[v]>1) xent=v;
	}
	init();
	dfs(1);
	cin>>m;
	//cout<<m<<'\n';//REMEMBER TO DELETE!!!!!!!!!!!!!!!!
	while(m--)
	{
		cin>>s>>t>>o1>>o2>>r;
		if(c==1)
		{
			if(s==t) cout<<1;
			else if(!o1&&!o2)
			{
				if(s==xent||t==xent) cout<<(r>=2);
				else cout<<(r>=3);
			}
			else if(o1&&o2)
			{
				if(s==xent||t==xent) cout<<2+2*(r>=2);
				else cout<<3+4*(r>=2)+2*(r>=3);
				//my brain full of Xaleid scopiX
			}
			else
			{
				if(o1) swap(s,t);
				if(s==xent||t==xent) cout<<1+(r>=2);
				else cout<<1+(r>=2)+(r>=3);
				//afraid that Verse X counts as bad words
			}
		}
		else if(r==1)
		{
			if(!o1&&!o2) cout<<(s==t);
			else if(o1&&o2) cout<<d[s]+d[t]-2*d[lca(s,t)]+1;
			else cout<<1;
		}
		else cout<<0;
		cout<<'\n';
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
