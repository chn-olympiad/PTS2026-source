#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
int c,t,n,m,s[5005],dp[5005][5005],sz[5005],ans;
vector<int> g[5005];
int ksm(int a,int b)
{
	int ans = 1;
	while(b)
	{
		if(b % 2) ans = (ans * a) % mod;
		a = (a * a) % mod;
		b /= 2;
	}
	return ans;
}
void dfs0(int u,int fa)
{
	sz[u] = 1;
	for(int v : g[u])
	{
		if(v == fa) continue;
		dfs0(v,u);
		sz[u] += sz[v];
	}
	if(fa) ans += sz[u];
}
vector<int> node;
int l[5005],sum,no;
void dfs(int step)
{
	if(step > m)
	{
		int fz = 1,fm = 0;
		for(int i = 1; i <= m; i++)
		{
			fm += l[node[i]];
			fm %= mod;
			fz *= dp[node[i]][l[node[i]]];
			fz %= mod;
//			cout << l[node[i]] << " ";
		}
//		cout << endl;
		sum += fz*ksm(fm,mod-2)%mod;
		sum %= mod;
		return;
	}
	if(node[step] == no)
	{
		dfs(step+1);
		return;
	}
	for(int i = 1; i <= n; i++)
	{
		if(dp[node[step]][i])
		{
			l[node[step]] = i;
			dfs(step+1);
//			cout << step << "choose" << i << endl;
		}
	}
}
void dfs1(int u,int fa)
{
	if(g[u].size() == 1 && fa)
	{
		dp[u][1] = 1;
		return;
	}
	if(!g[u].size())
	{
		return;
	}
	for(int v : g[u])
	{
		if(v == fa) continue;
		dfs1(v,u);
	}
	m = sum = 0;
	node.resize(1);
	for(int v : g[u])
	{
		if(v == fa) continue;
		m++;
		node.push_back(v);
	}
	for(int i = 1; i <= n; i++)
	{
		for(int v : g[u])
		{
			if(v == fa) continue;
			if(!dp[v][i-1]) continue;
//			if(u == 1) cout << v << " " << i << "k\n";
			no = v;
			l[no] = i-1;
			sum = 0;
			dfs(1);
			sum = (sum*l[v])%mod;
			dp[u][i] += sum;
			dp[u][i] %= mod;
			ans -= sum*sz[v]%mod;
			ans %= mod;
//			cout << sum << endl;
		}
	}
}
void init()
{
	memset(dp,0,sizeof(dp));
	memset(sz,0,sizeof(sz));
	memset(s,0,sizeof(s));
	ans = 0;
	for(int i = 1; i <= n; i++) g[i].clear();
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	cout << (ksm(3,mod-2)) << endl;
	cin >> c >> t;
	while(t--)
	{
		cin >> n;
		init();
		for(int i = 1; i < n; i++)
		{
			int u,v;
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs0(1,0);
		dfs1(1,0);
//		for(int i = 1; i <= n; i++)
//		{
//			for(int j = 1; j <= n; j++)
//			{
//				cout << dp[i][j] << " ";
//			}
//			cout << endl;
//		}
		cout << (ans%mod+mod)%mod << '\n';
	}
	return 0;
}
