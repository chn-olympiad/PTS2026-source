#include<bits/stdc++.h>
using namespace std; 

const int N = 1e5 + 10;
const int L = 21;

int n,c;
vector<int>p[N];

int st[N][L],dep[N],vis[N],rt;
void dfs(int u,int fa)
{
	st[u][0]=fa;
	dep[u]=dep[fa]+1;
	for(int j=1;j<L;j++)
		st[u][j]=st[st[u][j-1]][j-1];
	for(auto v : p[u])
		if(v!=fa)dfs(v,u);
}
int lca(int u,int v)
{
	if(dep[u]>dep[v]) swap(u,v);
	for(int j=L-1;j>=0;j--)
		if((dep[v]-dep[u]>>j)&1)
			v=st[v][j];	
	if(u==v) return u;
	for(int j=L-1;j>=0;j--)
		if(st[u][j]!=st[v][j])
			u=st[u][j],v=st[v][j];
	return st[u][0]; 
}
void solve()
{
	dfs(1,0);
	int q,ox,oy,s,t,r;
	cin>>q;
	while(q--)
	{
		cin>>s>>t>>ox>>oy>>r;
		int d=dep[s]+dep[t]-2*dep[lca(s,t)];
		int ans=0;
		if(!ox&&!oy) ans=0;
		else if(ox&&oy) ans=d+1;
		else ans=1;
//			if(p[t].size()==1) ans+=(ox?d:1);
//			if(p[s].size()==1&&oy) ans+=(ox?d:0);
		cout<<ans<<"\n";
	}
}
void solve2()
{
	for(int i=1,u,v;i<n;i++)
	{
		cin>>u>>v;
		if(vis[u]) rt=u;
		if(vis[v]) rt=v;
		vis[u]=vis[v]=1;
	}
	int q,ox,oy,s,t,r;
//	cout<<rt<<"\n";
	cin>>q;
	while(q--)
	{
		cin>>s>>t>>ox>>oy>>r;
		int ans=0;
		if(s==t) ans=1;
		else if(s==rt)
		{
			ans+=oy+(r>1);
			if(ox) ans+=1+((r>1)&&oy);
		}
		else if(t==rt)
		{
			ans+=(r>1)+ox;
			if(oy) ans+=1+((r>1)&&ox); 
		}
		else
		{
			ans+=(r>2)+(r>2)*(ox&&oy)+(ox&&oy)+ox+oy;
			if(ox) ans+=(oy+1)*(r>1);
			if(oy) ans+=(ox+1)*(r>1);
		}
		cout<<ans<<"\n";
	}
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	if(c==1) {solve2();return 0;}
	for(int i=1,u,v;i<n;i++)
	{
		cin>>u>>v;
		p[u].push_back(v);
		p[v].push_back(u);
	}
//	cout<<"------------";
	if(c==2){solve();return 0;}
	return 0;
}
