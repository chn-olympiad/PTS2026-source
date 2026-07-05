#include<bits/stdc++.h>
using namespace std;
constexpr int N=1e5+5;
int c;
int n, q;
int at[N], dfnl[N], dfnr[N], cnt, f[18][N], dep[N];
vector<int> e[N];
void dfs(int x, int fa)
{
	dfnl[x]=++cnt;
	at[cnt]=x;
	for(auto v : e[x])
	{
		if(v==fa)continue;
		dep[v]=dep[x]+1;
		dfs(v, x);
	}
	dfnr[x]=cnt;
	f[0][dfnl[x]]=fa;
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin>>c>>n;
	for(int i=1, u, v; i<n; i++)
	{
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	cin>>q;
	if(c==2)
	{
		dfs(1, 0);
		for(int i=1; i<18; i++)
		{
			for(int j=1; j+(1<<i)-1<=n; j++)
			{
				if(dep[f[i-1][j]]<dep[f[i-1][j+(1<<i-1)]])f[i][j]=f[i-1][j];
				else f[i][j]=f[i-1][j+(1<<i-1)];
			}
		}
		auto query=[&](int x, int y)
		{
			if(x==y)return x;
			x=dfnl[x], y=dfnl[y];
			if(x>y)swap(x, y);
			x++;
			int z=__lg(y-x+1);
			if(dep[f[z][x]]<dep[f[z][y]])return f[z][x];
			else return f[z][y];
		};
		while(q--)
		{
			int s, t, ox, oy, r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0 && oy==0)
			{
				if(s==t)cout<<"1\n";
				else cout<<"0\n";
			}
			else
			{
				if(ox==1 && oy==1)cout<<dep[s]+dep[t]-2*dep[query(s, t)]+1<<"\n";
				else cout<<"1\n";
			}
		}
		return 0;
	}
}