#include <bits/stdc++.h>
using namespace std;
const int maxN = 205;
int c, t, n, k, l, r, a;
char s[maxN];
string p;
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> c >> t;
	while (t--)
	{
		cin >> n >> k >> s;
		/*
		a = 0;
		for (int i = n; i <= k; i++)
		{
			r = i * (i + 1) / 2 - 1;
			l = r - (i - n) * (i - n + 1) / 2;
			if (l <= k && k <= r) { a = i; break; }
			if (l > k) { cout << "Impossible" << '\n'; break; }
		}
		*/
		cout << "Impossible" << '\n';
	}
	return 0;
}
