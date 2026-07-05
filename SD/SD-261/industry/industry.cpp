#include <bits/stdc++.h>
using ll=long long;
using namespace std;
using pii=pair<int,int>;
const int N=2005;
mt19937 rnd(time(0));

namespace Sub1
{
	const int N=1e5+5;
	
	int n,m;
	vector<int> G[N];
	int deg[N],rt,cnt;
	
	inline int sum(int x,int y,int r)
	{
		++cnt;
		if(x==y) return 1;
		if(x==rt)
		{
			if(r<2) return 0;
			return 1;
		}
		if(y==rt&&r>1) return 1;
		if(r>2) return 1;
		return 0;
	}
	
	void solve()
	{
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int u,v;cin>>u>>v;
			deg[u]++,deg[v]++;
		}
		for(int i=1;i<=n;i++)
			if(deg[i]!=1) rt=i;
		cin>>m;
		for(int i=1;i<=m;i++)
		{
			int s,t,ox,oy,r;cnt=0;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0)
				cout<<sum(s,t,r)<<'\n';
			else if(ox==0&&oy==1)
			{
				if(s==t) cout<<sum(s,t,r)<<'\n';
				else if(s==rt||t==rt)
				{
					int p=s==rt?t:s;
					int res=sum(s,p,r)+sum(s,rt,r);
					cout<<res<<'\n';
				}
				else
				{
					int res=sum(s,s,r)+sum(s,rt,r)+sum(s,t,r);
					cout<<res<<'\n';
				}
			}
			else if(ox==1&&oy==0)
			{
				if(s==t) cout<<sum(s,t,r)<<'\n';
				else if(s==rt||t==rt)
				{
					int p=s==rt?t:s;
					int res=sum(p,t,r)+sum(rt,t,r);
					cout<<res<<'\n';
				}
				else
				{
					int res=sum(s,t,r)+sum(rt,t,r)+sum(t,t,r);
					cout<<res<<'\n';
				}
			}
			else if(ox==1&&oy==1)
			{
				if(s==t) cout<<sum(s,t,r)<<'\n';
				else if(s==rt||t==rt)
				{
					int p=s==rt?t:s;
					int res=sum(p,rt,r)+sum(p,p,r)
						+sum(rt,rt,r)+sum(rt,p,r);
					cout<<res<<'\n';
				}
				else
				{
					int res=sum(s,s,r)+sum(s,rt,r)+sum(s,t,r)
						+sum(rt,s,r)+sum(rt,rt,r)+sum(rt,t,r)
						+sum(t,s,r)+sum(t,rt,r)+sum(t,t,r);
					
					cout<<res<<'\n';
				}
			}
		}
	}
}

namespace Sub2
{
	const int N=1e5+5;
	
	int n,m;
	vector<int> G[N];
	int dep[N],top[N],fa[N],hev[N],siz[N];
	
	void dfs(int u)
	{
		siz[u]=1,dep[u]=dep[fa[u]]+1;
		for(int v:G[u])
		{
			if(v==fa[u]) continue;
			fa[v]=u,dfs(v);
			siz[u]+=siz[v];
			if(siz[v]>siz[hev[u]]) hev[u]=v;
		}
	}
	
	void dfs1(int u,int Top)
	{
		top[u]=Top;
		if(hev[u]) dfs1(hev[u],Top);
		for(int v:G[u]) 
			if(v!=hev[u]&&v!=fa[u]) dfs1(v,v);
	}
	
	int lca(int x,int y)
	{
		while(top[x]!=top[y])
		{
			if(dep[top[x]]<dep[top[y]]) swap(x,y);
			x=fa[top[x]];
		}
		if(dep[x]<dep[y]) swap(x,y);
		return y;
	}
	
	void solve()
	{
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int u,v;cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1),dfs1(1,1);
		cin>>m;
		while(m--)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0) cout<<(s==t)<<'\n';
			else if(ox!=oy) cout<<1<<'\n';
			else
			{
				int cnt=0;
				int x=s,y=t;
				s=lca(x,y);
				int sum=dep[x]-dep[s]+dep[y]-dep[s]+1;
				cout<<sum<<'\n';
			}
		}
	}
}

namespace Sub56
{
	const int N=15;
	
	int n,m;
	struct Node
	{
		vector<Node*> x;
		bool operator>(const Node &y) const {
			int p=x.size(),q=y.x.size();
			for(int i=0;i<min(p,q);i++)
			{
				if(*x[i]>*y.x[i]) return 1;
				else if(*y.x[i]>*x[i]) return 0;
			}
			return p>q;
		}
		
		void Sort()
		{
			for(int i=0;i<x.size();i++)
				for(int j=1;j<x.size();j++)
					if(*x[j]>*x[j-1]) swap(x[j-1],x[j]);
			return ;
		}
	};
	vector<int> G[N];
	Node x[2][N];
	int dfn[N],ed[N],ord[N],tim;
	
	void dfs(int u,int fa)
	{
		dfn[u]=++tim;ord[tim]=u;
		for(int v:G[u]) if(v!=fa) dfs(v,u);
		ed[u]=tim;
	}
	
	void solve()
	{
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int u,v;cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,1);
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=n;j++)
			{
				int v=ord[j];
				if(j==dfn[i]) continue;
				if(j>dfn[i]&&j<ed[j])
					x[0][i].x.push_back(&x[0][v]);
				else x[1][i].x.push_back(&x[0][v]);
			}
			x[0][i].Sort(),x[1][i].Sort();
		}
		cin>>m;
		while(m--)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)
			{
				cout<<1<<'\n';
				continue;
			}
			vector<Node> p;
			for(int j=1;j<=n;j++)
			{
				int v=ord[j];
				if(j==dfn[s]) continue;
				if(j>dfn[s]&&j<ed[j]) p.push_back(x[0][v]);
				else p.push_back(x[1][v]);
			}
			Node val;
			if(dfn[t]>dfn[s]&&dfn[t]<=ed[s]) val=x[0][t];
			else val=x[1][t];
			int cnt=1;
			for(auto &x:p) cnt+=x>val;
			if(cnt<r) cout<<1<<'\n';
			else cout<<0<<'\n';
		}
	}
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;cin>>c;
	if(c==1) return Sub1::solve(),0;
	else if(c==2) return Sub2::solve(),0;
	else return Sub56::solve(),0;
	return 0;
}
