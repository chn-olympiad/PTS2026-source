#include <bits/stdc++.h>
using namespace std;
const int MAXN=1e5+10;
int n,c,k,q,head[MAXN],s,t,o1,o2,r;
int p[MAXN][20],d[MAXN],x;
struct edge{
	int v,nxt;
}e[MAXN<<1];
void adde(int u,int v)
{
	e[++k]={v,head[u]},head[u]=k;
	e[++k]={u,head[v]},head[v]=k;
}
void dfs(int u,int fa)
{
	d[u]=d[fa]+1,p[u][0]=fa;
	for(int i=1;i<=17;i++) p[u][i]=p[p[u][i-1]][i-1];
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v!=fa) dfs(v,u);
	}
}
int lca(int u,int v)
{
	if(d[u]<d[v]) swap(u,v);
	for(int i=17;~i;i--) if(d[p[u][i]]>=d[v]) u=p[u][i];
	if(u==v) return u;
	for(int i=17;~i;i--) if(p[u][i]!=p[v][i]) u=p[u][i],v=p[v][i];
	return p[u][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++) cin>>u>>v,adde(u,v);
	dfs(1,0);
	if(c==1)
	{
		x=1;
		for(int i=1;i<=n;i++)
		{
			int cnt=0;
			for(int j=head[i];j;j=e[j].nxt) ++cnt;
			if(cnt>1)
			{
				x=i;
				break;
			}
		}
	}
	cin>>q;
	while(q--)
	{
		cin>>s>>t>>o1>>o2>>r;
		if(c==1)
		{
			if(n==2)
			{
				if(s==t) cout<<1<<endl;
				else if(!o1 && !o2) cout<<(r>1)<<endl;
				else if(o1 && o2) cout<<2+2*(r>1)<<endl;
				else cout<<1+(r>1)<<endl;
			}
			else
			{
				if(s==t) cout<<1<<endl;
				else if(!o1 && !o2)
				{
					if(s==x || t==x) cout<<(r>1)<<endl;
					else cout<<(r>2)<<endl;
				}
				else if(o1 && o2)
				{
					if(s==x || t==x) cout<<2+2*(r>1)<<endl;
					else cout<<3+2*(r>2)+4*(r>1)<<endl;
				}
				else
				{
					if(s==x || t==x) cout<<1+(r>1)<<endl;
					else cout<<1+(r>1)+(r>2)<<endl;
				}
			}
		}
		else
		{
			if(!o1 && !o2) cout<<(s==t)<<endl;
			else if(o1 && o2)
			{
				int fa=lca(s,t);
				cout<<d[s]+d[t]-2*d[fa]+1<<endl;
			}
			else cout<<1<<endl;
		}
	}
}
//Lost.
//I hate D1T3 and D2.