#include <bits/stdc++.h>
//#define int long long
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

int n, m;
int a[N], b[N], c[N];

inline void solve()
{
	cin >> n >> m;
	for (int i = 1; i <= n; ++i)
		cin >> a[i];
	for (int i = 1; i <= m; ++i)
		cin >> b[i];
	for (int i = 0; i < (1 << (n - m)); ++i)
	{
		for (int j = 1; j <= n; ++j)
			c[j] = a[j];
		int now = n;
		for (int j = 0; j < n - m; ++j)
			if (i >> j & 1)
			{
				// L
				int val = c[1] ^ c[2];
				for (int i = 1; i <= now - 2; ++i)
					c[i] = c[i + 2];
				c[--now] = val;
			}
			else
			{
				// R
				int val = c[now] ^ c[now - 1];
				for (int i = now - 1; i > 1; --i)
					c[i] = c[i - 1];
				c[1] = val, --now;
			}
		int ok = 1;
		for (int i = 1; i <= now; ++i)
			if (c[i] != b[i])
			{
				ok = 0;
				break;
			}
		if (ok)
		{
			cout << "Yes\n";
			for (int j = 0; j < n - m; ++j)
				if (i >> j & 1)
					cout << 1 << ' ';
				else
					cout << 2 << ' ';
			cout << '\n';
			return;
		}
	}
	cout << "No\n";
}

inline void solve2()
{
	cin >> n >> m;
	int s1 = 0;
	for (int i = 1; i <= n; ++i)
		cin >> a[i], s1 ^= a[i];
	for (int i = 1; i <= m; ++i)
		cin >> b[i];
	if (s1 == b[1])
	{
		cout << "Yes\n";
		for (int i = 1; i < n; ++i)
			cout << 1 << ' ';
		cout << '\n';
	}
	else
		cout << "No\n";
}

namespace Sub3
{
	int pre[N];
	inline void solve()
	{
		cin >> n >> m;
		for (int i = 1; i <= n; ++i)
			cin >> a[i];
		for (int i = 1; i <= m; ++i)
			cin >> b[i];
		int s1 = 0, s2 = 0;
		for (int i = 1; i <= n; ++i)
			s1 ^= a[i], pre[i] = pre[i - 1] ^ a[i];
		for (int i = 1; i <= m; ++i)
			s2 ^= b[i];
		if (s1 != s2)
		{
			cout << "No\n";
			return;
		}
		else if (n % 3 == 0)
		{
			// A 序列的长度必须不为 3 的倍数 
			for (int k = 1; k <= n; ++k)
				if (k % 3 == 1)
				{
					for (int i = 3; i <= n; i += 3)
					{
						int j = i + k - 1;
						if (j > n)
							j -= n;
						int val = 0;
						if (i <= j)
							val = pre[i - 1] ^ pre[j];
						else
							val = pre[i - 1] ^ pre[j] ^ pre[n];
						if (val == b[1])
						{
							cout << "Yes\n";
							for (int i = 1; i <= n - m; ++i)
								cout << 1 << ' ';
							cout << '\n';
							return;
						}
					}
				}
				else if (k % 3 == 2)
				{
					for (int i = 2; i <= n; i += 3)
					{
						int j = i + k - 1;
						if (j > n)
							j -= n;
						int val = 0;
						if (i <= j)
							val = pre[i - 1] ^ pre[j];
						else
							val = pre[i - 1] ^ pre[j] ^ pre[n];
						if (val == b[1])
						{
							cout << "Yes\n";
							for (int i = 1; i <= n - m; ++i)
								cout << 1 << ' ';
							cout << '\n';
							return;
						}
					}
				}
		}
		else if (n % 3 == 2)
		{
			for (int k = 1; k <= n; ++k)
				if (k % 3 == 1)
				{
					for (int i = 1; i <= n; i += 3)
					{
						int j = i + k - 1;
						if (j > n)
							break;
						int val = 0;
						val = pre[i - 1] ^ pre[j];
						if (val == b[1])
						{
							cout << "Yes\n";
							for (int i = 1; i <= n - m; ++i)
								cout << 1 << ' ';
							cout << '\n';
							return;
						}
					}
				}
				else if (k % 3 == 2)
				{
					for (int i = 3; i <= n; i += 3)
					{
						int j = i + k - 1;
						if (j > n)
							break;
						int val = 0;
						val = pre[i - 1] ^ pre[j];
						if (val == b[1])
						{
							cout << "Yes\n";
							for (int i = 1; i <= n - m; ++i)
								cout << 1 << ' ';
							cout << '\n';
							return;
						}
					}
					for (int i = 2; i <= n; i += 3)
					{
						int j = i + k - 1;
						if (j > n)
							break;
						int val = 0;
						val = pre[i - 1] ^ pre[j];
						if (val == b[2])
						{
							cout << "Yes\n";
							for (int i = 1; i <= n - m; ++i)
								cout << 1 << ' ';
							cout << '\n';
							return;
						}
					}
				}
		}
		else
		{
			for (int k = 1; k <= n; ++k)
				if (k % 3 == 1)
				{
					for (int i = 2; i <= n; i += 3)
					{
						int j = i + k - 1;
						if (j > n)
							break;
						int val = 0;
						val = pre[i - 1] ^ pre[j];
						if (val == b[1])
						{
							cout << "Yes\n";
							for (int i = 1; i <= n - m; ++i)
								cout << 1 << ' ';
							cout << '\n';
							return;
						}
					}
				}
				else if (k % 3 == 2)
				{
					for (int i = 1; i <= n; i += 3)
					{
						int j = i + k - 1;
						if (j > n)
							break;
						int val = 0;
						val = pre[i - 1] ^ pre[j];
						if (val == b[1])
						{
							cout << "Yes\n";
							for (int i = 1; i <= n - m; ++i)
								cout << 1 << ' ';
							cout << '\n';
							return;
						}
					}
					for (int i = 3; i <= n; i += 3)
					{
						int j = i + k - 1;
						if (j > n)
							break;
						int val = 0;
						val = pre[i - 1] ^ pre[j];
						if (val == b[2])
						{
							cout << "Yes\n";
							for (int i = 1; i <= n - m; ++i)
								cout << 1 << ' ';
							cout << '\n';
							return;
						}
					}
				}
		}
		cout << "No\n";
	}
}

namespace Sub4
{
	inline void solve()
	{
		cin >> n >> m;
		for (int i = 1; i <= n; ++i)
			cin >> a[i];
		for (int i = 1; i <= m; ++i)
			cin >> b[i];
		int s1 = 0, s2 = 0;
		for (int i = 1; i <= n; ++i)
			s1 ^= a[i];
		for (int i = 1; i <= m; ++i)
			s2 ^= b[i];
		if (s1 == s2)
		{
			for (int i = 1; i <= n; ++i)
			{
				int pre = 0, pos = 1;
				for (int j = i; j <= n; ++j)
				{
					pre ^= a[j];
					if (pre == b[pos])
					{
						++pos, pre = 0;
						if (pos == m + 1)
						{
							cout << "Yes\n";
							for (int i = 0; i < n - m; ++i)
								cout << 1 << ' ';
							cout << '\n';
							return;
						}
					}
				}
				for (int j = 1; j < i; ++j)
				{
					pre ^= a[j];
					if (pre == b[pos])
					{
						++pos, pre = 0;
						if (pos == m + 1)
						{
							cout << "Yes\n";
							for (int i = 0; i < n - m; ++i)
								cout << 1 << ' ';
							cout << '\n';
							return;
						}
					}
				}
			}
			cout << "No\n";
		}
		else
			cout << "No\n";
	}
}

namespace Sub5
{
	int stk[N];
	inline void solve()
	{
		cin >> n >> m;
		for (int i = 1; i <= n; ++i)
			cin >> a[i];
		for (int i = 1; i <= m; ++i)
			cin >> b[i];
		int s1 = 0, s2 = 0;
		for (int i = 1; i <= n; ++i)
			s1 ^= a[i];
		for (int i = 1; i <= m; ++i)
			s2 ^= b[i];
		if (s1 == s2)
		{
			int top = 0, need = (n - m) / 3, pos = m;
			if ((n - m) % 3)
			{
				cout << "No\n";
				return;
			}
			int i;
			for (i = n; i > max(0, m - need); i -= 2)
			{
				stk[++top] = a[i] ^ a[i - 1];
				if (i - 1 <= max(0, m - need))
				{
					cout << "No\n";
					return;
				}
				if (top >= 2)
				{
					int val = stk[top] ^ stk[top - 1];
					if (val == b[pos])
						top -= 2, --pos, ++i, a[i - 2] = b[pos];
				}
			}
//			while (top && stk[top] == b[pos])
//				--top, ++pos;
			if (pos == m && !top)
			{
				cout << "Yes\n";
				for (int i = 0; i < n - m; ++i)
					cout << 1 << ' ';
				cout << '\n';
			}
			else
				cout << "No\n";
//			int now = n;
//			vector<int> op;
//			for (int i = 0; i < n - m; i += 3)
//			{
//				op.emplace_back(2);
//				op.emplace_back(2);
//				op.emplace_back(1);
//				a[now - 3] = a[now-3]^a[now-2]^a[now-1]^a[now];
//				now -= 3 ;
//			}
//			assert(now == m);
//			for (int i = 1; i <= now; ++i)
//				if (a[i] != b[i])
//				{
//					cout << "No\n";
//					return;
//				}
//			cout << "Yes\n";
//			for (int &i : op)
//				cout << i << ' ';
//			cout << '\n';
		}
		else
			cout << "No\n";
	}
}

signed main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(false);
	int c, T;
	cin >> c >> T;
	while (T--)
	{
		if (c < 3)
			solve();
		else if (c == 3)
			solve2();
		else if (c <= 6)
			Sub3::solve();
		else if (c <= 11)
			Sub5::solve();
		else
			Sub4::solve();
	}
	return 0;
}

// 我放弃了追忆过去 

