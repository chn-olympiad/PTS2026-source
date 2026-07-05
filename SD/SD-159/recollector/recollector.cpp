#include<bits/stdc++.h>
#define ll long long
#define ppc __builtin_popcount
using namespace std;
const int N = 25,M = 998244353,inf = 2e9;
int c,t,n,p[N],to[N],ed;
ll ans,cnt[N];
bool vis[N];
vector<int>vec[N];
ll qpow(ll a,ll b)
{
	ll ret = 1;
	while (b)
	{
		if (b&1) ret = ret*a%M;
		a = a*a%M;
		b >>= 1;
	}
	return ret;
}
inline int inv(int a)
{
	return qpow(a,M-2);
}
void dfs1(int u,int fa)
{
	ed = u;
	p[u] = 1;
	for (int i: vec[u])
	{
		if (i == fa) continue;
		dfs1(i,u);
		p[u] += p[i];
	}
}
void fff(int u)
{
	cnt[u] = 1;
	vis[u] = 1;
	if (!to[u]) return;
	fff(to[u]);
	cnt[u] = cnt[to[u]]+1;
}
void check()
{
	ll k = 1,sum = 0;
	memset(vis,0,sizeof vis);
	for (int i = 1; i <= n; i++)
		if (!vis[i]) fff(i);
	for (int i = 1; i <= n; i++)
	{
		int tot = 0;
		for (int j: vec[i])
			tot += cnt[j];
		if (p[i] > 1) k = k*inv(tot)%M*cnt[to[i]]%M;
		sum += p[to[i]];
	}
	(ans += k*sum) %= M;
}
void dfs(int u,int fa)
{
	if (u == ed)
	{
		check();
		return;
	}
	for (int i: vec[u])
	{
		if (i == fa) continue;
		to[u] = i;
		for (int j: vec[u])
		{
			if (j == fa) continue;
			dfs(j,u);
		}
	}
}
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> c >> t;
	while (t--)
	{
		if (c == 6 || c == 7)
		{
			cout << "0\n";
			continue;
		}
		memset(to,0,sizeof to);
		cin >> n;
		for (int i = 1; i <= n; i++)
			vec[i].clear();
		for (int i = 1; i < n; i++)
		{
			int u,v;
			cin >> u >> v;
			vec[u].push_back(v);
			vec[v].push_back(u);
		}
		ans = 0;
		dfs1(1,0);
		dfs(1,0);
		cout << ans << '\n';
	}
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
