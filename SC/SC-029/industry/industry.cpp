#include<bits/stdc++.h>
using namespace std;
mt19937 mt(time(0));
const int _N = 2000,N = 1e5;
int _c,n,m;
int d[N + 5];
vector <int> e[N + 5];
int u,v,ox,oy,r;
int dfn[N + 5],cntdfn,dep[N + 5];
template <class T,T solve(T,T)> struct ST
{
	T v[20][N + 5];
	void init(int n)
	{
		for(int i = 0;i < __lg(n);i++)
			for(int j = 2 << i;j <= n;j++)
				v[i + 1][j] = solve(v[i][j],v[i][j - (1 << i)]);
	}
	int query(int l,int r)
	{
		int i = __lg(r - l + 1);
		return solve(v[i][r],v[i][l + (1 << i) - 1]);
	}
};
int Min(int u,int v)
{
	return dfn[u] < dfn[v] ? u : v;
}
ST <int,Min> LCA;
int lca(int u,int v)
{
	if(u == v)return u;
	if(dfn[u] > dfn[v])swap(u,v);
	return LCA.query(dfn[u] + 1,dfn[v]);
}
int dis(int u,int v)
{
	return dep[u] + dep[v] - 2 * dep[lca(u,v)];
}
void dfs1(int u,int fa)
{
	dfn[u] = ++cntdfn;
	LCA.v[0][dfn[u]] = fa;
	dep[u] = dep[fa] + 1;
	for(auto v : e[u])
		if(v != fa)dfs1(v,u);
}
int H[N + 5];
#define u64 unsigned long long
u64 h[N + 5];u64 val1,val2;
void dfs_hash(int u,int fa)
{
	h[u] = val1;
	H[u] = 0;
	for(auto v : e[u])
	{
		if(v != fa)
		{
			dfs_hash(v,u);
			h[u] = h[u] * (h[v] + 1);
			H[u] = max(H[u],H[v]);
		}
	}
	for(int i = 1;i < e[u].size();i++)
		if(e[u][i] == fa)swap(e[u][i],e[u][0]);
	h[u] ^= val2;
	H[u]++;
}
int flag[N + 5];
bool check(int u,int v)
{
	if(H[u] != H[v])return H[u] > H[v];
	if(flag[v])return 0;
	if(flag[u])return 1;
	for(int i = 1;i < e[u].size()&&i < e[v].size();i++)
		if(h[e[u][i]] != h[e[v][i]])
			return check(e[u][i],e[v][i]);
	return (e[u].size() > e[v].size());
}
void dfs2(int u,int fa)
{
	for(auto v : e[u])
		if(v != fa)dfs2(v,u);
	if(!fa)flag[u] = 1;
	else flag[u] = 0;
	sort(e[u].begin() + 1,e[u].end(),check);
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>_c;
	cin>>n;
	for(int i = 1;i < n;i++)
		cin>>u>>v,
		e[u].push_back(v),
		e[v].push_back(u);
	if(_c == 1)
	{
		int rt = 0;
		for(int i = 1;i <= n;i++)
			if(e[i].size() >= 3 - 1)rt = i;
		cin>>m;
		for(int i = 1;i <= m;i++)
		{
			cin>>u>>v>>ox>>oy>>r;
			if(ox == 0&&oy == 0)
			{
				if(u == v)cout<<"1\n";
				else if(u == rt&&v != rt)cout<<(r >= 2 ? 1 : 0)<<"\n";
				else if(u != rt&&v == rt)cout<<(r >= 2 ? 1 : 0)<<"\n";
				else cout<<(r >= 3 ? 1 : 0)<<"\n";
			}
			if(ox == 1&&oy == 0)
			{
				if(u == v)cout<<"1\n";
				else if(u == rt&&v != rt)cout<<(r >= 2 ? 2 : 1)<<"\n";
				else if(u != rt&&v == rt)cout<<(r >= 2 ? 2 : 1)<<"\n";
				else 
				{
					if(r >= 3)cout<<3<<"\n";
					else if(r >= 2)cout<<2<<"\n";
					else cout<<1<<"\n";
				}
			}
			if(ox == 0&&oy == 1)
			{
				if(u == v)cout<<"1\n";
				else if(u == rt&&v != rt)cout<<(r >= 2 ? 2 : 1)<<"\n";
				else if(u != rt&&v == rt)cout<<(r >= 2 ? 2 : 1)<<"\n";
				else 
				{
					if(r >= 3)cout<<3<<"\n";
					else if(r >= 2)cout<<2<<"\n";
					else cout<<1<<"\n";
				}
			}
			if(ox == 1&&oy == 1)
			{
				if(u == v)cout<<"1\n";
				else if(u == rt&&v != rt)cout<<(r >= 2 ? 4 : 2)<<"\n";
				else if(u != rt&&v == rt)cout<<(r >= 2 ? 4 : 2)<<"\n";
				else 
				{
					if(r >= 3)cout<<9<<"\n";
					else if(r >= 2)cout<<7<<"\n";
					else cout<<3<<"\n";
				}
			}
		}
		return 0;
	}
	if(_c == 2)
	{
		dfs1(1,0);
		LCA.init(n);
		cin>>m;
		for(int i = 1;i <= m;i++)
		{
			cin>>u>>v>>ox>>oy>>r;
			if(ox == 0&&oy == 0)
			{
				if(u == v)cout<<"1\n";
				else cout<<"0\n";
			}
			if(ox == 1&&oy == 0)
			{
				cout<<"1\n";
			}
			if(ox == 0&&oy == 1)
			{
				cout<<"1\n";
			}
			if(ox == 1&&oy == 1)
			{
				cout<<dis(u,v) + 1<<"\n";
			}
		}
		return 0;
	}
	if(_c == 5||_c == 6||_c == 7||_c == 8)
	{
		cin>>m;
		for(int i = 1;i <= m;i++)
		{
			cin>>u>>v>>ox>>oy>>r;
			val1 = mt();
			val2 = mt();
			dfs_hash(u,0);
			dfs2(u,0);
			int cnt = 0;
			for(int j = 1;j <= n;j++)
				if(check(j,v))cnt++;
			cout<<(cnt < r ? 1 : 0)<<"\n";
		}
		return 0;	
	}
}