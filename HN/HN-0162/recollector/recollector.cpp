// /*
#include<bits/stdc++.h>
typedef int int32;
#define int long long
using namespace std;
const int N = 5e3 + 5, mod = 998244353;
int c, t, n, sz[N], ans;
vector<int>nbr[N];
int power(int x, int k)
{
	int sum = 1;
	while (k)
	{
		if (k & 1)
			sum = sum * x % mod;
		k >>= 1;
		x = x * x % mod;
	}
	return sum;
}
pair<map<int, int>, int>dfs(int x, int fa)
{
	sz[x] = 1;
	if (!(nbr[x].size() - !!fa))
	{
		map<int, int>mp;
		mp[1] = 1;
		return { mp,1 };
	}
	vector<map<int, int>>a;
	vector<int>c;
	map<int, int>mp;
	int sum = 0;
	for (auto& nxt : nbr[x])
		if (nxt != fa)
		{
			auto tmp = dfs(nxt, x);
			a.push_back(tmp.first);
			c.push_back(nxt);
			sum *= tmp.second;
			sum %= mod;
			sz[x] += sz[nxt];
		}
	int tmp1 = 0;
	sum = power(sum, mod - 2);
	vector<int>b;
	auto f = [&](int i, int y, auto& f) -> void
	{
		if (i == a.size())
		{
			int tmp = 0;
			for (int j = 0; j < a.size(); j++)
				tmp += b[j];
			for (int j = 0; j < a.size(); j++)
			{
				mp[b[j]] += y;
				tmp1 += y;
				ans = (ans +
					(sz[x] - 1 - sz[c[j]]) *
					power(tmp, mod - 2) % mod * b[j] *
					y % mod * sum % mod) % mod;
			}
			return;
		}
		for (auto& j : a[i])
		{
			b.push_back(j.first + 1);
			f(i + 1, y * j.second, f);
			b.pop_back();
		}
		return;
	};
	f(0, 1, f);
	return { mp,tmp1 * (nbr[x].size() - !!fa) % mod };
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	while (t--)
	{
		cin >> n;
		for (int i = 1; i < n; i++)
		{
			int x, y;
			cin >> x >> y;
			nbr[x].push_back(y);
			nbr[y].push_back(x);
		}
		// dfs(1, 0);
		cout << ans << '\n';
		ans = 0;
		for (int i = 1; i <= n; i++)
			nbr[i].clear();
	}
	return 0;
}
/*/
#include<bits/stdc++.h>
typedef int int32;
#define int long long
using namespace std;
const int N = 5e3 + 5, mod = 998244353;
int c, t, n, sz[N], ans;
vector<int>nbr[N];
int power(int x, int k)
{
	int sum = 1;
	while (k)
	{
		if (k & 1)
			sum = sum * x % mod;
		k >>= 1;
		x = x * x % mod;
	}
	return sum;
}
vector<pair<int, int>>dfs1(int x,
	vector<pair<vector<pair<int, int>>, int>>& a)
{
	vector<pair<int, int>>b, st;
	st.push_back({ 0,0 });
	while (!st.empty())
	{
		auto& x = st.back();
		if (x.first == a.size())
		{
			for (int i = 0; i < a.size(); i++)
			{

			}
			st.pop_back();
			continue;
		}
		x.second++;
		if (x.second == a[x.first].first.size())
		{
			st.pop_back();
			continue;
		}
	}
}
vector<pair<int, int>>dfs(int x, int fa)
{
	sz[x] = 1;
	if (!(nbr[x].size() - !!fa))
		return { {1,1} };
	vector<pair<vector<pair<int, int>>, int>>a;
	for (auto& nxt : nbr[x])
		if (nxt != fa)
		{
			a.push_back({ dfs(nxt, x),nxt });
			sz[x] += sz[nxt];
		}
	return dfs1(x, a);
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	while (t--)
	{
		cin >> n;
		for (int i = 1; i < n; i++)
		{
			int x, y;
			cin >> x >> y;
			nbr[x].push_back(y);
			nbr[y].push_back(x);
		}
		dfs(1, 0);
		cout << ans << '\n';
		ans = 0;
		for (int i = 1; i <= n; i++)
			nbr[i].clear();
	}
	return 0;
}
//*/