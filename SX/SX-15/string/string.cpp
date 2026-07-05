#include <bits/stdc++.h>
using namespace std;
const int MAXN = 220;

int n, k;
string s;

void solve1 ()
{
	bool suc = 0;
	string ans;
	for (int l = n; l <= 15; ++ l)
	{
		if (suc) break;
		for (int c = 0; c < (1 << l) - 1; ++ c)
		{
			ans = " ";
			for (int i = l - 1; i >= 0; -- i)
			{
				if ((c >> i) & 1) ans += '1';
				else ans += '0';
			}
			bool flag = 0;
			for (int i = 1; i <= l - n + 1; ++ i)
			{
				string tmp = " ";
				for (int j = i; j <= i + n - 1; ++ j)
				{
					tmp += ans[j];
				}
				if (tmp == s) flag = 1;
			}
			if (!flag) continue;
			int cnt = 0;
			for (int i = 1; i <= l; ++ i)
			{
				string tmp = " ";
				for (int j = i; j <= l; ++ j)
				{
					tmp += ans[j];
					if (tmp < s) cnt ++;
				}
			}
			if (cnt == k)
			{
				suc = 1;
				string res;
				for (int i = 1; i <= l; ++ i) res += ans[i];
				cout << res << '\n';
				break;
			}
		}
	}
	if (!suc)
	{
		cout << "Impossible" << '\n';
	}
}

void solve2 ()
{
	int cnt = (n + 1) * n / 2;
	cnt --;
	if (n == 1 || k < cnt)
	{
		cout << "Impossible" << '\n';
		return;
	}
	int rem = (k - cnt) % (n - 1);
	int a = (k - cnt) / (n - 1);
	int mxrem = rem;
	int lth = 0, mnlth = 1000000000, mnb = 0;
	int now = n - 2;
	int b = 0;

	while (rem < (n - 1) * n / 2)
	{
		int tp = rem;
		lth = n + a - b;
		now = n - 2;
		while (tp)
		{
			lth ++;
			while (now * (now + 1) / 2 > tp) now --;
			lth += now;
			tp -= now * (now + 1) / 2;
		}
		if (lth < mnlth)
		{
			mnlth = lth;
			mxrem = rem;
			mnb = b;
		}
		rem += n - 1;
		b ++;
	}

	now = n - 2;
	for (int i = 1; i <= n + a - mnb; ++ i) cout << '0';
	while (mxrem)
	{
		cout << '1';
		while (now * (now + 1) / 2 > mxrem) now --;
		for (int i = 1; i <= now; ++ i) cout << '0';
		mxrem -= now * (now + 1) / 2;
	}
	cout << '\n';
}

void solve3 ()
{
	int cnt = (n + 1) * n / 2;
	cnt --;
	if (n == 1 || (k - cnt) % (n - 1))
	{
		cout << "Impossible" << '\n';
		return;
	}
	int a = (k - cnt) / (n - 1);
	for (int i = 1; i <= n + a; ++ i) cout << '1';
	cout << '\n';
}

signed main ()
{
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);

	ios :: sync_with_stdio (0);
	cin.tie (0);
	cout.tie (0);

	int c, T; cin >> c >> T;
	while (T --)
	{
		cin >> n >> k;
		cin >> s;
		s = ' ' + s;
		if (c >= 1 && c <= 3)
		{
			solve1 ();
		}
		if (c >= 4 && c <= 6)
		{
			solve2 ();
		}
		if (c >= 7 && c <= 9)
		{
			solve3 ();
		}
	}

	return 0;
}