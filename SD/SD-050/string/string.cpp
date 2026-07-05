#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5010;
const int mod = 998244353;

inline int power(int a, int b, int c)
{
	int ans = 1;
	while (b)
	{
		if (b & 1)
			ans = ans * a % c;
		a = a * a % c, b >>= 1;
	}
	return ans;
}

inline int inversion(int x)
{
	return power(x, mod - 2, mod);
}

char s[N];
inline void solve()
{
	int n, k;
	cin >> n >> k;
	string s;
	cin >> s;
	for (int len = n; len <= 15; ++len) // TODO: len=15
	{
		for (int i = 0; i < (1 << len); ++i)
		{
			string t;
			for (int j = 0; j < len; ++j)
				if (i >> j & 1)
					t += '1';
				else
					t += '0';
			int ok = 0;
			for (int j = 0; j + n - 1 < len; ++j)
			{
				string sub;
				for (int k = j; k < j + n; ++k)
					sub += t[k];
//				if (t == "0101")
//					cerr << "dbg " << j << ' ' << sub << ' ' << s << ' ' << (int)(sub == s) << '\n';
				if (sub == s)
				{
					ok = 1;
					break;
				}
			}
			if (ok)
			{
//				if (t == "0101")
//					cerr << "hyw " << ok << ' ' << s << ' ' << t << '\n';
				int cnt = 0, K = k;
				for (int j = 0; j < len; ++j)
					for (int k = j; k < len; ++k)
					{
						string sub;
						for (int p = j; p <= k; ++p)
							sub += t[p];
						if (sub < s)
						{
							++cnt;
							if (cnt > K)
								goto label;
						}
					}
				label:;
//				if (t == "0101")
//					cerr << "cnt = " << cnt << '\n';
				if (cnt == k)
				{
					cout << t << '\n';
					return; 
				}
			}
		}
	}
	cout << "Impossible\n";
}

namespace Sub2
{
	int buc[N], f[N][2], g[N][2], h[N][2];
	inline void init() {}
	inline void solve2()
	{
		int n, k;
		string s;
		cin >> n >> k >> s;
		assert(count(s.begin(), s.end(), '0') == n);
		int lim = n * (n + 1) / 2 - 1;
		if (k >= lim)
		{
			for (int i = 1; i <= 2010; ++i)
			{
				if (i < n)
					buc[i] = i * (i + 1) / 2;
				else if (i == n)
					buc[i] = i * (i + 1) / 2 - 1;
				else
				{
					buc[i] = 0;
					for (int j = 1; j <= i; ++j)
						buc[i] += min(i - j + 1, n - 1);
				}
			}
			if (k == lim)
				cout << s << '\n';
			else
			{
				memset(f, 0x3f, sizeof f);
				f[0][0] = 0;
				for (int i = 1; i <= k; ++i)
					for (int j = 1; j <= 2010; ++j)
						if (i >= buc[j])
						{
							if (j >= n)
							{
								int val = f[i - buc[j]][0] + j + 1;
								if (f[i][1] > val)
									f[i][1] = val, g[i][1] = j, h[i][1] = 0;
								val = f[i - buc[j]][1] + j + 1;
								if (f[i][1] > val)
									f[i][1] = val, g[i][1] = j, h[i][1] = 1;
							}
							else
							{
								int val = f[i - buc[j]][0] + j + 1;
								if (f[i][0] > val)
									f[i][0] = val, g[i][0] = j, h[i][0] = 0;
								val = f[i - buc[j]][1] + j + 1;
								if (f[i][1] > val)
									f[i][1] = val, g[i][1] = j, h[i][1] = 1;
							}
						}
				// MinLength: f[k][1]-1
//				cerr << "Min Length: " << f[k][1] - 1 << '\n';
				if (f[k][1] > 1e8)
					cout << "Impossible\n";
				else
				{
					int pos = k, pos2 = 1;
					vector<char> res;
					while (pos)
					{
						res.emplace_back('1');
						for (int i = 0; i < g[pos][pos2]; ++i)
							res.emplace_back('0');
						int npos2 = h[pos][pos2];
						pos -= buc[g[pos][pos2]];
						pos2 = npos2;
					}
					res.pop_back();
					for (char &i : res)
						cout << i;
					cout << '\n';
				}
			}
		}
		else
			cout << "Impossible\n";
	}
}

signed main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(false);
	int c, T;
	cin >> c >> T;
	if (c > 3 && c <= 6)
		Sub2::init();
	while (T--)
	{
		if (c <= 3)
			solve();
		else if (c <= 6)
			Sub2::solve2();
	}
	return 0;
}
