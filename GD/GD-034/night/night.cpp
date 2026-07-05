#include <bits/stdc++.h>
using namespace std;

constexpr int N = 255;

int cid, t, n, m;
array<int, N> a, b;

namespace BF
{
	string ans, fans; 
	deque<int> va; 
	inline void dfs()
	{
		if (va.size() < m || fans != "#") return;
		if (va.size() == m)
		{
			bool ok = 1;
			for (int i = 1; i <= m; i++) ok &= (va[i - 1] == b[i]);
			if (ok)
			{
				fans = ans;
			}
			return;
		}
		int x = va[0], y = va[1];
		ans += "1";
		va.pop_front(), va.pop_front(), va.emplace_back(x ^ y);
		dfs();
		ans.pop_back();
		va.pop_back();
		va.emplace_front(y), va.emplace_front(x);
		int vv = va.back();
		va.pop_back();
		int vd = va.back();
		va.pop_back();
		va.emplace_front(vv ^ vd);
		ans += "2";
		dfs();
		ans.pop_back();
		va.pop_front();
		va.emplace_back(vd);
		va.emplace_back(vv);
	}
	inline void solve()
	{
		fans = "#";
		ans.clear();
		int xs = 0;
		for (int i = 1; i <= n; i++) xs ^= a[i];
		int ys = 0;
		for (int i = 1; i <= m; i++) ys ^= b[i];
		if (xs != ys) cout << "No\n";
		else
		{
			va.clear();
			for (int i = 1; i <= n; i++) va.emplace_back(a[i]);
			dfs();
			if (fans == "#") cout << "No\n";
			else
			{
				cout << "Yes\n";
				for (auto &x : fans) cout << x << " ";
				cout << "\n";
			}
		}
	}
}

mt19937_64 rnd(91723632);

int rd(int l, int r)
{
	uniform_int_distribution<int> rg(l, r);
	return rg(rnd);
}

namespace Subtask2 // m = 2
{
	deque<int> va;
	string ans; 
	inline void op1()
	{
		ans += "1";
		va.emplace_back(va[0] ^ va[1]);
		va.pop_front(), va.pop_front();
	}
	inline void op2()
	{
		ans += "2";
		va.emplace_front(va[va.size() - 1] ^ va[va.size() - 2]);
		va.pop_back(), va.pop_back();
	}
	inline void solve()
	{
		ans.clear();
		int xs = 0;
		for (int i = 1; i <= n; i++) xs ^= a[i];
		int ys = 0;
		for (int i = 1; i <= m; i++) ys ^= b[i];
		if (xs != ys) cout << "No\n";
		else
		{
			if (n == 2)
			{
				if (a[1] == b[1] && a[2] == b[2])
				{
					cout << "Yes\n\n";
				}
				else cout << "No\n";
				return;
			}
			for (int x = 0; x <= n; x++)
			{
				for (int y = 0; y + x < n; y++)
				{
					if (!x && !y) continue;
					int nx = x, ny = y;
					ans = "";
					va.clear();
					for (int i = 1; i <= n; i++) va.emplace_back(a[i]);
					while (nx + ny != 1)
					{
						if (nx >= 2)
						{
							op1();
							nx -= 2, ny++;
						}
						else if (ny >= 2)
						{
							op2();
							ny -= 2, nx++;
						}
						else break;
					}
					if (nx + ny != 1) continue;
					if (nx == 1)
					{
						nx = 0, ny = va.size() - 1;
					}
					else
					{
						ny = 0, nx = va.size() - 1;
					}
					while (nx + ny != 1)
					{
						if (nx >= 2)
						{
							op1();
							nx -= 2, ny++;
						}
						else if (ny >= 2)
						{
							op2();
							ny -= 2, nx++;
						}
						else break;
					}
					if (va.size() == 2 && va[0] == b[1] && va[1] == b[2])
					{
						cout << "Yes\n";
						for (auto &x : ans) cout << x << " ";
						cout << "\n";
						goto Esd;	
					} 
				}
			}
			cout << "No\n";
			Esd:;
		}
	}	
}

namespace Subtask3
{
	array<bool, N> ok; 
	array<int, N> s;
	deque<int> va;
	array<array<array<bool, 2>, N>, N> f; 
	array<array<array<int, 2>, N>, N> from;
	string ans; 
	inline void op1()
	{
		ans += "1";
		va.emplace_back(va[0] ^ va[1]);
		va.pop_front(), va.pop_front();
	}
	inline void op2()
	{
		ans += "2";
		va.emplace_front(va[va.size() - 1] ^ va[va.size() - 2]);
		va.pop_back(), va.pop_back();
	}
	inline int qlr(int l, int r)
	{
		return s[r] ^ s[l - 1];
	}
	inline void solve()
	{
		for (int i = 1; i <= n; i++) s[i] = s[i - 1] ^ a[i];
		for (int c = 1; c <= n; c++)
		{
			int nx = 0, ny = c;
			while (nx + ny > 1)
			{
				if (nx >= 2)
				{
					nx -= 2, ny++;
				}
				else if (ny >= 2)
				{
					ny -= 2, nx++;
				}
				else break;
			}
			ok[c] = (nx == 0 && ny == 1);
		}
		ans.clear();
		va.clear();
		int xs = 0;
		for (int i = 1; i <= n; i++) xs ^= a[i], va.emplace_back(a[i]);
		int ys = 0;
		for (int i = 1; i <= m; i++) ys ^= b[i];
		if (xs != ys) cout << "No\n";
		else
		{
			if (n == m)
			{
				bool ok = 1;
				for (int i = 1; i <= n; i++) ok &= (a[i] == b[i]);
				if (ok)
				{
					cout << "Yes\n\n";
				}
				else cout << "No\n";
				return;
			}
			for (int i = 0; i <= n + 1; i++)
			{
				for (int j = 0; j <= m + 1; j++) f[i][j].fill(0), from[i][j].fill(-1);
			}
			f[n + 1][m][0] = 1;
			for (int i = n + 1; i > 4; i--)
			{
				for (int j = 4; j <= m; j++)
				{
					if (f[i][j][0])
					{
						for (int x = i - 1; x >= 4; x--)
						{
							if (ok[i - x] && qlr(x, i - 1) == b[j])
							{
								f[x][j - 1][(i - x) == 1] = 1;
								from[x][j - 1][(i - x) == 1] = i;
							}
						}
					}
					if (f[i][j][1])
					{
						if (qlr(i - 1, i - 1) == b[j])
						{
							f[i - 1][j - 1][1] = 1;
							from[i - 1][j - 1][1] = i;
						}
					}
				}
			}
			if (f[4][3][0] || f[4][3][1]) 
			{
				cout << "Yes\n";
				int nowx = 4, nowy = 3, nd = (f[4][3][0] ? 0 : 1);
				vector<pair<int, int>> segs;
				while (nowx <= n)
				{
					if (!nd)
					{
						int nxt = from[nowx][nowy][nd];
						segs.emplace_back(nowx, nxt - 1);
						nowx = nxt;
						nowy++;
					}
					else
					{
						int nxt = from[nowx][nowy][nd];
						nowy++;
						if (f[nxt][nowy][1]) nd = 1;
						else nd = 0;
						nowx = nxt;
					}
				}
				reverse(segs.begin(), segs.end());
				for (auto &x : segs)
				{
					int nx = 0, ny = x.second - x.first + 1;
					while (!(nx == 2 && ny == 0))
					{
						if (nx >= 2)
						{
							op1(); 
							nx -= 2, ny++;
						}
						else if (ny >= 2)
						{
							op2();
							ny -= 2, nx++;
						}
						else break;
					}
				}
				reverse(segs.begin(), segs.end());
				for (auto &x : segs)
				{
					op1();
				}
				for (auto &x : ans) cout << x << " ";
				cout << "\n";
			}
			else cout << "No\n";
		}
	}	
}

int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> cid >> t;
	while (t--)
	{
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >> b[i];
		if (cid <= 2) BF::solve();
		else if (cid == 3)
		{
			int xs = 0, ys = 0;
			for (int i = 1; i <= n; i++) xs ^= a[i];
			for (int i = 1; i <= m; i++) ys ^= b[i];
			if (xs != ys) cout << "No\n";
			else
			{
				cout << "Yes\n";
				for (int i = 1; i <= n - m; i++) cout << "1 ";
				cout << "\n";
			}
		}
		else if (cid <= 6) Subtask2::solve();
		else if (cid <= 11) Subtask3::solve();
	}
	return 0;
}
