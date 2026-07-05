#include<bits/stdc++.h>
# define rep(i, j, k) for (int i = j; i <= k; ++i)
# define per(i, j, k) for (int i = j; i >= k; --i)
# define N 202
# define K 3002
using namespace std;

int cccc, T, n, m, a[1005], b[1005], c[1005];
void solvebf()
{
	if (n == m)
	{
		bool ok = true; rep(i, 1, n) ok &= (a[i] == b[i]);
		if (ok) cout << "Yes\n\n"; else cout << "No\n";
		return;
	}
	rep(i, 0, (1 << (n - m)) - 1)
	{
		rep(j, 1, n) c[42 + j] = a[j];
		int l = 43, r = 42 + n;
		rep(j, 0, n - m - 1) if (i & (1 << j)) c[++r] = (c[l] ^ c[l + 1]), l += 2; else c[--l] = (c[r] ^ c[r - 1]), r -= 2;
		bool ok = true;
		rep(j, 1, m) if (b[j] != c[l + j - 1]) {ok = false; break;}
		if (ok)
		{
			cout << "Yes\n";
			rep(j, 0, n - m - 1) if (i & (1 << j)) cout << "1 "; else cout << "2 ";
			cout << '\n';
			return;
		}
	}
	cout << "No\n";
}
signed main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);\
	// T = 1000;
	cin >> cccc >> T;
	while (T--)
	{
		cin >> n >> m;
		rep(i, 1, n) cin >> a[i];
		rep(i, 1, m) cin >> b[i];
		// n = 16, m = 2, a[1] = 1;
		if (m == 1)
		{
			int xr = 0; rep(i, 1, n) xr ^= a[i];
			if (xr != b[1]) {cout << "No\n"; continue;}
			cout << "Yes\n";
			rep(i, 1, n - 1) cout << "1 ";
			cout << '\n';
			continue;
		}
		if (n <= 16) solvebf();
	}
	return 0;
}