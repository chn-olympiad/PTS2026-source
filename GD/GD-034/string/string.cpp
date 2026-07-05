#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr int N = 205, M = 6005, K = 2005, LM = 4005;

int tc, n, k, cid, m;
string s, t, ans;

inline bool check()
{
	string rs = s;
	rs.erase(rs.begin());
	if (t.find(rs) == string::npos) return false;
	int cnt = 0;
	for (int i = 1; i <= m; i++)
	{
		int now = 1;
		for (int j = i; j <= m; j++)
		{
			if (now > n || t[j] > s[now]) break;
			if (t[j] < s[now])
			{
				cnt += m - j + 1;
				break;
			}
			if (now != n) cnt++;
			now++;	
		}
		if (cnt > k) return false;
	}
	return (cnt == k);
}

inline void dfs(string s)
{
	m = s.size() - 1;
	if (m > 15) return;
	if (ans != "#" && m >= ans.size() - 1) return;
	t = s;
	if (check())
	{
		ans = s;
		return;
	}
	dfs(s + '0'), dfs(s + '1');
}

namespace Subtask2
{
	array<array<int, 2>, M> f, from;
	array<ll, M> val;
	void solve()
	{
		for (int i = 1; i < M; i++)
		{
			val[i] = 0;
			for (int j = 1; j <= i; j++)
			{
				val[i] += min(n - 1, i - j + 1);
			}
			if (val[i] > k)
			{
				for (int j = i + 1; j < M; j++) val[j] = k + 1;
				break;
			}
		}
		for (int i = 0; i < M; i++) f[i].fill((int)1e9), from[i].fill(-1);
		f[0][0] = 0;
		for (int i = 1; i < M; i++)
		{ 
			if (val[i] <= k)
			{
				f[val[i]][i >= n] = i;
				from[val[i]][i >= n] = i;
			}
		}
		for (int i = 0; i < k; i++)
		{
			for (int j = 1; j < M; j++)
			{
				if (val[j] + i > k) break;
				for (int x = 0; x <= 1; x++)
				{
					if (f[val[j] + i][x | (j >= n)] > f[i][x] + j + 1)
					{
						f[val[j] + i][x | (j >= n)] = f[i][x] + j + 1;
						from[val[j] + i][x | (j >= n)] = j;
					}
				}
			}
		}
		if (f[k][1] != (int)1e9)
		{
			string str = "";
			int now = k, fg = 1;
			while (now)
			{
				int len = from[now][fg];
				for (int x = 1; x <= len; x++) str += "0";
				str += "1";
				if (!fg)
				{
					now -= val[len];
				}
				else
				{
					if (len < n) now -= val[len];
					else
					{
						now -= val[len];
						if (f[now][0] < f[now][1]) fg = 0;
						else fg = 1;
					}
				}
			}
			if (str.back() == '1') str.pop_back();
			cout << str << "\n";
		}
		else cout << "Impossible\n";
	}
}

namespace Subtask3
{
	array<ll, M> val;
	array<array<array<tuple<int, int, bool>, 2>, K>, LM> from;
	array<array<array<bool, 2>, K>, LM> f;
	void solve()
	{
		for (int i = 0; i < LM; i++) 
		{
			for (int j = 0; j < K; j++) f[i][j].fill(0), from[i][j].fill(make_tuple(-1, -1, -1));
		}
		f[0][0][0] = 1;
		for (int i = 1; i < LM; i++)
		{
			val[i] = 0;
			for (int j = 1; j <= i; j++) val[i] += min(i - j + 1, n - 1);
		}
		for (int i = 1; i < LM; i++)
		{
			if (val[i] <= k)
			{
				f[i][val[i]][i >= n] = 1;
				from[i][val[i]][i >= n] = make_tuple(i, 0, 0);
			}
		}
		for (int i = 0; i + 1 < LM; i++)
		{
			if (f[i][k][1]) break;
			bool oks = 0;
			for (int j = 0; j < k; j++)
			{
				if (f[i][j][0])
				{
					oks = 1;
					for (int x = 0; x + 1 + i < LM; x++)
					{
						// extra x 1
						ll nj = j + (i + 1) + val[x];
						nj += 1ll * (i + 1) * min(x, n - 1);
						if (nj > k) break;
						f[i + 1 + x][nj][x >= n] = 1;
						from[i + 1 + x][nj][x >= n] = make_tuple(x, j, 0);
					}
				}
				if (f[i][j][1])
				{
					oks = 1;
					for (int x = 0; x + 1 + i < LM; x++)
					{
						// extra x 1
						ll nj = j + (i + 1) + val[x];
						nj += 1ll * (i + 1) * min(x, n - 1);
						if (nj > k) break;
						f[i + 1 + x][nj][1] = 1;
						from[i + 1 + x][nj][1] = make_tuple(x, j, 1);
					}
				}
			}
			if (!oks) break;
		}
		for (int i = 1; i < LM; i++)
		{
			if (f[i][k][1])
			{
				int nowx = i, nowy = k, nd = 1;
				string ans = "";
				while (nowx > 0)
				{
					int g = get<0>(from[nowx][nowy][nd]), dd = get<1>(from[nowx][nowy][nd]), pp = get<2>(from[nowx][nowy][nd]);
					for (int c = 1; c <= g; c++) ans += "1";
					if ((nowx - (g + 1)) >= 0) ans += "0";
					nowx -= g + 1;
					nowy = dd;
					nd = pp;
				}
				cout << ans << "\n";
				goto Ed;
			}
		}
		cout << "Impossible\n";
		Ed:;
	}
}

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> cid >> tc;
	while (tc--)
	{
		cin >> n >> k >> s;
		s = " " + s;
		if (cid <= 3)
		{
			ans = "#";
			dfs("#");
			if (ans == "#") cout << "Impossible\n";
			else cout << ans.substr(1) << "\n";
		}
		else if (cid >= 4 && cid <= 6)
		{
			Subtask2::solve();
		}
		else if (cid >= 7 && cid <= 9)
		{
			Subtask3::solve();
		}
	}
	return 0;
} 
