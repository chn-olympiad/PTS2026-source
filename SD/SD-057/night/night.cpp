#include <bits/stdc++.h>
using namespace std;
int n, m;
typedef long long ll;
const int N = 260;
ll a[N], b[N], p[N];
int ans[N];
bool got;
deque<ll> q;
inline void calc()
{
	for (int i = 1; i <= n; i++) q.push_back(a[i]);
	for (int i = 1; i <= n - m; i++)
		if (ans[i] == 1)
		{
			int x = q.front();
			q.pop_front();
			int y = q.front();
			q.pop_front();
			q.push_back(x ^ y);
		}
		else
		{
			int x = q.back();
			q.pop_back();
			int y = q.back();
			q.pop_back();
			q.push_front(x ^ y);
		}
	for (int i = 1; i <= m; i++) a[i] = q.front(), q.pop_front();
}
inline void dfs(int x)
{
	if (got) return;
	if (x > n - m)
	{
		calc();
		bool same = true;
		for (int i = 1; i <= m; i++)
			if (a[i] != b[i])
			{
				same = false;
				break;
			}
		for (int i = 1; i <= n; i++) a[i] = p[i];
		if (same)
		{
			got = true;
			cout << "Yes\n";
			for (int i = 1; i < x; i++) cout << ans[i] << " ";
			cout << "\n";
		}
		return;
	}
	ans[x] = 1, dfs(x + 1), ans[x] = 2, dfs(x + 1);
}
inline void solve()
{
	cin >> n >> m, got = false;
	for (int i = 1; i <= n; i++) cin >> a[i], p[i] = a[i];
	for (int j = 1; j <= m; j++) cin >> b[j];
	if (m == 1 || n > 20)
	{
		ll sum = 0;
		for (int i = 1; i <= n; i++) sum ^= a[i];
		if (sum == b[1]) 
		{
			cout << "Yes\n";
			for (int i = 1; i < n; i++) cout << "1 ";
			cout << "\n";
		}
		else cout << "No\n";
		return;
	}
	dfs(1);
	if (!got) cout << "No\n";
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c, T;
	cin >> c >> T;
	while (T--) solve();
	return 0;
}

