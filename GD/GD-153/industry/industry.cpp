#include <iostream>
#include <cstdio>
#include <vector>

using namespace std;

const int N = 100010;
vector<int>G[N],a,b;
int n,rt,dep[N],f[N][18];

int F1(int x,int y)
{
	if(x == rt)
	{
		if(y == x) return 1;
		else return 2;
	}
	else
	{
		if(y == x) return 1;
		else if(y == rt) return 2;
		else return 3;
	}
}

void DFS(int u,int father)
{
	f[u][0] = father;
	dep[u] = dep[father] + 1;
	for(int i = 1;(1<<i) <= dep[u];i++) f[u][i] = f[f[u][i - 1]][i - 1];
	for(int i = 0;i < G[u].size();i++)
	{
		int v = G[u][i];
		if(v == father) continue;
		DFS(v,u);
	}
	return;
}

int LCA(int x,int y)
{
	if(dep[x] < dep[y]) swap(x,y);
	int d = dep[x] - dep[y];
	for(int i = 17;i >= 0;i--) if((d>>i)&1) x = f[x][i];
	if(x == y) return x;
	for(int i = 17;i >= 0;i--)
	{
		if(f[x][i] != f[y][i])
		{
			x = f[x][i];
			y = f[y][i];
		}
	}
	return f[x][0];
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int c,m;
	cin>>c>>n;
	for(int i = 1;i < n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	DFS(1,0);
	if(c == 1) for(rt = 1;rt <= n;rt++) if(G[rt].size() == n - 1) break;
	cin>>m;
	while(m--)
	{
		int s,t,ox,oy,r,ans = 0;
		cin>>s>>t>>ox>>oy>>r;
		a.clear();
		b.clear();
		if(c == 1)
		{
			if(s == t)
			{
				a.push_back(s);
				b.push_back(s);
			}
			else
			{
				if(!ox) a.push_back(s);
				else
				{
					a.push_back(s);
					a.push_back(t);
					if(s != rt&&t != rt) a.push_back(rt);
				}
				if(!oy) b.push_back(t);
				else
				{
					b.push_back(s);
					b.push_back(t);
					if(s != rt&&t != rt) b.push_back(rt);
				}
			}
			for(int i = 0;i < a.size();i++) for(int j = 0;j < b.size();j++) if(F1(a[i],b[j]) <= r) ans++;
		}
		else if(c == 2)
		{
			if(s == t) ans = 1;
			else
			{
				if(ox == 0&&oy == 0) ans = 0;
				else if(ox == 1&&oy == 1)
				{
					int lca = LCA(s,t);
					ans = dep[s] - dep[lca] + dep[t] - dep[lca] + 1;
				}
				else ans = 1;
			}
		}
		cout<<ans<<endl;
	}
	return 0;
} 
