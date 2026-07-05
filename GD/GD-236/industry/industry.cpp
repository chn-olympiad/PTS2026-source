#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c;
int n;
int d[N];
int rt;
vector<int> G[N];
int m;
int dep[N];
int Fa[N][22];
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1;
	Fa[u][0]=fa;
	for(int i=1;i<=20;i++)Fa[u][i]=Fa[Fa[u][i-1]][i-1];
	for(int i=0;i<G[u].size();i++)
	{
		int v=G[u][i];
		if(v==fa)continue;
		dfs(v,u);
	}
}
int LCA(int u,int v)
{
	if(dep[u]>dep[v])swap(u,v);
	for(int i=20;i>=0;i--)
		if(dep[Fa[v][i]]>=dep[u])v=Fa[v][i];
	if(u==v)return u;
	for(int i=20;i>=0;i--)
		if(Fa[u][i]!=Fa[v][i])u=Fa[u][i],v=Fa[v][i];
	return Fa[u][0];
}
vector<int> vc[N];

int cmp(int x,int y)
{
	for(int i=0;i<min(vc[y].size(),vc[x].size());i++)
	{
		int cp=cmp(vc[x][i],vc[y][i]);
		if(cp==0)return 0;
		else if(cp==1)return 1;
	}
	if(vc[x].size()==vc[y].size())return 2;
	else if(vc[x].size()<vc[y].size())return 0;
	else return 1;
}
bool CMP(int x,int y)
{
	int X=cmp(x,y);
	if(X==1||x==2)return true;
	else return false;
}
vector<int> son[N]; 
void dfs2(int u,int fa)
{
	vc[u].clear(),son[u].clear();
	for(int i=0;i<G[u].size();i++)
	{
		if(G[u][i]==fa)continue;
		dfs2(G[u][i],u);
		son[u].push_back(G[u][i]);
		for(int j=0;j<son[G[u][i]].size();j++)son[u].push_back(son[G[u][i]][j]);
	}
	vc[u]=son[u];
	sort(vc[u].begin(),vc[u].end(),CMP);
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	if(c==1)
	{
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
			d[u]++,d[v]++;
		}
		for(int i=1;i<=n;i++)
			if(d[i]==n-1)rt=i;
		cin>>m;
		while(m--)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> X;
			if(ox==0)X.push_back(s);
			else
			{
				if(s==t)X.push_back(s);
				else if(s!=rt&&t!=rt)X.push_back(s),X.push_back(t),X.push_back(rt);
				else X.push_back(s),X.push_back(t);
			}
			vector<int> Y;
			if(oy==0)Y.push_back(t);
			else
			{
				if(s==t)Y.push_back(s);
				else if(s!=rt&&t!=rt)Y.push_back(s),Y.push_back(t),Y.push_back(rt);
				else Y.push_back(s),Y.push_back(t);
			}
			int ans=0;
			for(auto x:X)
			{
				for(auto y:Y)
				{
					int f=0;
					if(x==rt)
					{
						if(y==rt)f=1;
						else f=2;
					}
					else
					{
						if(y==rt)f=2;
						else if(y==x)f=1;
						else f=3;
					}
					if(f<=r)ans++;
				}
			}
			cout<<ans<<'\n';
		}
		return 0;
	}
	else if(c==2)
	{
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,0);
		cin>>m;
		while(m--)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0)cout<<(s==t)<<'\n';
			else if(ox==0&&oy==1)cout<<1<<'\n';
			else if(ox==1&&oy==0)cout<<1<<'\n';
			else if(ox==1&&oy==1)cout<<dep[s]+dep[t]-2*dep[LCA(s,t)]+1<<'\n';
		}
		return 0;
	}
	else
	{
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		cin>>m;
		while(m--)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0)
			{
				dfs2(s,0);
				int ans=0;
				for(int i=1;i<=n;i++)
					if(cmp(i,t)==1)ans++;
				cout<<(ans+1<=r)<<'\n';
			}
		}
		return 0;
	}
	return 0;
}
