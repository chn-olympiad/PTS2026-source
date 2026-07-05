#include<bits/stdc++.h>

#define int long long 
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int N = 1e5 + 10;
int n,st[N][21],dep[N];
struct node{
	int ix;
	int Size,ey;
}Tree[N];
vector<int> g[N];
void init(int u,int fa)
{
	dep[u] = dep[fa] + 1;
	st[u][0] = fa;
	for(int i=1;i<=20;i++)
		st[u][i] = st[st[u][i-1]][i-1];
	for(int v:g[u])
		if(v != fa) init(v,u);
}
void DFS(int u,int fa)
{
	Tree[u] = node{u,0,0};
	if(g[u].size() == 1 && fa) Tree[u].Size = 1;
	for(int v:g[u])
		if(v != fa) 
		{
			DFS(v,u);
			Tree[u].Size += Tree[v].Size;
			Tree[u].ey += Tree[v].ey;
		}
	Tree[u].ey += Tree[u].Size;
	if(g[u].size() == 2 && fa) Tree[u].ey++;
}
int LCA(int x,int y)
{
	if(dep[x] < dep[y]) swap(x,y);
	for(int i=20;i>=0;i--)
		if((dep[x]-dep[y])&(1<<i)) x = st[x][i];
	if(x == y) return x;
	for(int i=20;i>=0;i--)
		if(st[x][i] != st[y][i]) x = st[x][i],y = st[y][i];
	return st[x][0];
}
bool check(int x,int y,int r)
{
	DFS(x,0);
	int pai = 1;
	for(int j=1;j<=n;j++)
		if(Tree[j].ey > Tree[y].ey) pai++;
	return pai<=r;
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int x,y;
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	init(1,0);
	int m;
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		int x,y,opx,opy,r;
		cin>>x>>y>>opx>>opy>>r;
//		if(x == y) {cout<<"0\n";continue;}
		if(c == 1)
		{
			if(!opx && !opy) 
			{
				if(g[x].size() != 1)
				{cout<<(r >= 2)<<"\n";continue;}
				else 
				{
					if(g[y].size() == 1) {cout<<(r >= 3)<<"\n";continue;}
					else {cout<<(r >= 2)<<"\n";continue;}
				}
			}
			else if(opx && opy)
			{
				if(g[x].size() == 1 && g[y].size() == 1)
				{
					cout<<(r >= 3) * 2 + 3 + (r >= 2) * 4 <<"\n";
					continue;
				}
				else
				{
					cout<<2 + (r >= 2) <<"\n";
					continue;
				}
			}
			else
			{
				if(g[x].size() == 1 && g[y].size() == 1)
				{
					cout<<(r >= 3) + 1 + (r >= 2) <<"\n";
					continue;
				}
				else
				{
					cout<<1 + (r >= 2) <<"\n";
					continue;
				}
			}
		}
		if(r == 1)
		{
			if(i == 2)
				i++,i--;
			if(opx && opy) 
			{
				int lca = LCA(x,y);
//				if(dep[x]+dep[y]-dep[lca]*2 == 0) {cout<<"0\n";continue;}
				cout<<(dep[x]+dep[y]-dep[lca]*2+1)<<"\n";
			}
			else 
			{
				if(!opx && !opy) cout<<(x == y)<<"\n";
				else cout<<"1\n";
			}
			continue;
		}
		else cout<<check(x,y,r)<<"\n";
	}
	return 0;
}