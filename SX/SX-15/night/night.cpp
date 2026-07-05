#include <bits/stdc++.h>
using namespace std;

vector <int> a, b;
int n, m;
deque <int> tmp;
vector <int> ans;

void solve1 ()
{
	int l = n - m;
	bool suc = 0;
	for (int s = 0; s < (1 << l); ++ s)
	{
		ans = {};
		for (int i = 1; i <= l; ++ i)
		{
			if (s & (1 << (i - 1))) ans.push_back (1);
			else ans.push_back (2);
		}
		tmp.clear ();
		for (auto i : a)
		{
			tmp.push_back (i);
		}
		for (auto i : ans)
		{
			if (i == 1)
			{
				int a1 = tmp.front ();
				tmp.pop_front ();
				int a2 = tmp.front ();
				tmp.pop_front ();
				tmp.push_back (a1 ^ a2);
			}
			else
			{
				int a1 = tmp.back ();
				tmp.pop_back ();
				int a2 = tmp.back ();
				tmp.pop_back ();
				tmp.push_front (a1 ^ a2);
			}
		}
		bool flag = 1;
		for (auto i : b)
		{
			if (tmp.front () != i) flag = 0;
			tmp.pop_front ();
		}
		if (flag)
		{
			suc = 1;
			cout << "Yes" << '\n';
			for (auto i : ans) cout << i << ' ';
			cout << '\n';
			break;
		}
	}
	if (!suc)
	{
		cout << "No" << '\n';
	}
}

void solve2 ()
{
	bool flag = 1;
	if ((n - m) % 3) flag = 0;
	for (int i = 0; i < m - 1; ++ i)
	{
		if (a[i] != b[i]) flag = 0;
	}
	int sum = 0;
	for (int i = m - 1; i < n; ++ i)
	{
		sum ^= a[i];
	}
	if (sum != b[m - 1]) flag = 0;
	if (flag)
	{
		cout << "Yes" << '\n';
		for (int i = 1; i <= (n - m) / 3; ++ i)
		{
			cout << '2' << ' ' << '2' << ' ' << '1' << ' ';
		}
		cout << '\n';
	}
	else cout << "No" << '\n';
}

signed main ()
{
	freopen ("night.in", "r", stdin);
	freopen ("night.out", "w", stdout);

	ios :: sync_with_stdio (0);
	cin.tie (0);
	cout.tie (0);

	int c, T; cin >> c >> T;
	while (T --)
	{
		a = {}, b = {};
		tmp.clear ();
		cin >> n >> m;
		for (int i = 1; i <= n; ++ i)
		{
			int u; cin >> u;
			a.push_back (u);
		}
		for (int i = 1; i <= m; ++ i)
		{
			int u; cin >> u;
			b.push_back (u);
		}
		if (c >= 1 && c <= 2)
		{
			solve1 ();
		}
		else if (c == 3)
		{
			int sum = 0;
			for (auto i : a) sum ^= i;
			if (sum == b[0])
			{
				cout << "Yes" << '\n';
				for (int i = 1; i <= n - m; ++ i) cout << 1 << ' ';
				cout << '\n';
			}
			else
			{
				cout << "No" << '\n';
			}
		}
		else if (c >= 7 && c <= 11)
		{
			solve2 ();
		}
		else
		{
			int sum1 = 0, sum2 = 0;
			for (auto i : a) sum1 ^= i;
			for (auto i : b) sum2 ^= i;
			if (sum1 == sum2)
			{
				cout << "Yes" << '\n';
				for (int i = 1; i <= n - m; ++ i) cout << 1 << ' ';
				cout << '\n';
			}
			else
			{
				cout << "No" << '\n';
			}
		}
	}

	return 0;
}