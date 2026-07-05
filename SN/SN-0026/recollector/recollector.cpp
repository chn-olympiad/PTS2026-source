// recollector

#include <bits/stdc++.h>

#define int long long
#define lnt long long

#define endl '\n'

using namespace std;

const lnt P = 998244353;

inline lnt qpow(lnt a, lnt t = P - 2)
{
	a = a % P;
	lnt c = 1;
	while (t)
	{
		if (t & 1)
			c = c * a % P;
		a = a * a % P;
		t = t / 2;
	}
	return c;
}

const int N = 5e3 + 5;

int c, T, n;

vector <int> g[N];

int far[N], cnt[N];
int dep[N], len[N];

namespace subtask_1
{
	int ans;
	int res;
	
	void dfs_init(int u, int f)
	{
		far[u] = f;
		for (int i = 0; i < g[u].size(); i ++)
		{
			int v = g[u][i];
			if (v == far[u])
				continue;
			dfs_init(v, u);
		}
	}
	
	inline bool judg(int s)
	{
		for (int i = 1; i <= n; i ++) cnt[i] = 0;
		for (int i = 2; i <= n; i ++)
			if ((s >> i - 2) & 1)
				cnt[far[i]] ++;
		for (int i = 1; i <= n; i ++)
			if (cnt[i] >= 2)
				return 0;
		for (int i = 1; i <= n; i ++) cnt[i] = 0;
		for (int i = 2; i <= n; i ++)
			if ((s >> i - 2) & 1)
				cnt[far[i]] = i;
		return 1;
	}
	
	void dfs_calc(int u)
	{
		if (g[u].size() == 1 && g[u][0] == far[u])
		{
			len[u] = 1;
			return;
		}
		int sum = 0;
		for (int i = 0; i < g[u].size(); i ++)
		{
			int v = g[u][i];
			if (v == far[u]) continue;
			dep[v] = dep[u] + (cnt[u] != v);
			dfs_calc(v);
			sum += len[v];
		}
		len[u] = len[cnt[u]] + 1;
		ans = ans * len[cnt[u]] % P * qpow(sum) % P;
	}
	
	inline bool chek() { return n <= 20; }
	inline void main()
	{
		res = 0;
		dfs_init(1, 0);
		for (int s = 0; s < (1 << n - 1); s ++)
		{
			ans = 1;
			if (judg(s) == 0) continue;
			dfs_calc(1);
			int sum = 0;
			for (int i = 1; i <= n; i ++)
				sum = (sum + dep[i]) % P;
			res = (res + sum * ans % P) % P;
		}
		cout << res << endl;
	}
}

namespace subtask_2
{
	inline bool chek() { return 1; }
	inline void main()
	{
		cout << 0 << endl;
	}
}

inline void init()
{
	for (int i = 0; i <= n; i ++)
	{
		g[i].clear();
	}
	cin >> n;
	for (int i = 1; i <  n; i ++)
	{
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
}

inline void work()
{
	if (n == 1)
	{
		cout << 0 << endl;
		return;
	}
	if (subtask_1::chek()) return subtask_1::main();
	if (subtask_2::chek()) return subtask_2::main();
}

signed main()
{
	freopen("recollector.in" , "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	
	cin >> c >> T;
	while (T --)
	{
		init();
		work();
	}
	
	return 0;
}
