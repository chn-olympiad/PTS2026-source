//xianshitieyizhongxue wangzhengqinghe 13891989834 chusan
#include<bits/stdc++.h>
#define fir first
#define sec second
#define mkp make_pair
#define ll long long
#define inf 1000000010
#define infll 4000000000000000010ll
#define mod 998244353
#define maxn 5000
using namespace std;
int byx, aqx, n, D[maxn + 10], FA[maxn + 10], SZ[maxn + 10], I[maxn + 10];
int ans, F[maxn + 10][maxn + 10], S[maxn + 10][maxn + 10], T[maxn + 10][maxn + 10]; 
vector<int> V[maxn + 10], X[maxn + 10];
int pw(int x, int y)
{
	int res = 1;
	while (y)
	{
		if (y & 1) res = 1ll * res * x % mod;
		x = 1ll * x * x % mod; y >>= 1;
	}
	return res;
}
int inv(int x)
{
	return pw(x, mod - 2);
}
void get_tree(int id, int fa)
{
	FA[id] = fa; SZ[id] = D[id] = 1;
	for (int i:V[id])
	{
		if (i == fa) continue;
		get_tree(i, id);
		SZ[id] += SZ[i]; D[id] = max(D[id], D[i] + 1);
	}
}
void get_ans(int id)
{
	if ((V[id].size() == 1) && (V[id][0] == FA[id])) 
	{
		F[id][1] = 1; X[id].push_back(1);
		return;
	}
	for (int i:V[id]) if (i != FA[id]) get_ans(i);
	for (int i:V[id])
	{
		if (i == FA[id]) continue;
		for (int j = 0;j <= n;j++) T[id][j] = 0;
		T[id][0] = 1;
		for (int u:V[id])
		{
			if ((u == FA[id]) || (u == i)) continue;
			for (int j = 0;j <= n;j++) S[id][j] = T[id][j], T[id][j] = 0;
			for (int j = 0;j <= n;j++) for (int t:X[u]) 
			{
				if (j + t > n) break;
				T[id][j + t] = (T[id][j + t] + 1ll * S[id][j] * F[u][t]) % mod; 
			}
		}
		for (int j = 0;j <= n;j++) for (int t:X[i])
		{
			if (j + t > n) break;
			int p = 1ll * T[id][j] * F[i][t] % mod * (1ll * t * I[j + t] % mod) % mod;
			F[id][t + 1] = (F[id][t + 1] + p) % mod;
			ans = (ans + 1ll * p * (SZ[id] - SZ[i] - 1)) % mod;
		}
	}
	for (int i = 0;i <= n;i++) if (F[id][i]) X[id].push_back(i);
}
void init()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	for (int i = 1;i <= maxn;i++) I[i] = inv(i);
}
void solve()
{
	cin >> n; ans = 0;
	for (int i = 1;i <= n;i++) for (int j = 1;j <= n;j++) F[i][j] = 0;
	for (int i = 1;i <= n;i++) V[i].clear(), X[i].clear();
	for (int i = 1;i < n;i++)
	{
		int u, v; cin >> u >> v;
		V[u].push_back(v); V[v].push_back(u);
	}
	get_tree(1, 0); get_ans(1);
	cout << ans << "\n";
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	init();
	cin >> byx >> aqx;
	while (aqx--) solve();
	return 0;
}
