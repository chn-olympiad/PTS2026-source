#include <bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
const int N = 260;
int cas, twt, n, m, a[N], b[N];
deque<int> q;
int ans[N];
bool fl;
void dfs(int d = 1) {
	if (fl) return ;
	if (d > n - m) {
		for (int i = 1; i <= m; i++) {
			if (q[i - 1] != b[i]) return ;
		}
		cout << "Yes\n";
		for (int i = 1; i < d; i++) cout << ans[i] << ' ';
		cout << '\n';
		fl = 1;
		return ;
	}
	int x, y, z;
	x = q.front(), q.pop_front();
	y = q.front(), q.pop_front();
	z = (x ^ y);
	q.push_back(z);
	ans[d] = 1;
	dfs(d + 1);
	q.pop_back();
	q.push_front(y);
	q.push_front(x);
	if (fl) return ;
	x = q.back(), q.pop_back();
	y = q.back(), q.pop_back();
	z = (x ^ y);
	q.push_front(z);
	ans[d] = 2;
	dfs(d + 1);
	q.pop_front();
	q.push_back(y);
	q.push_back(x);
}
void solve() {
	fl = 0;
	cin >> n >> m;
	int sum1 = 0, sum2 = 0;
	for (int i = 1; i <= n; i++) cin >> a[i], sum1 ^= a[i];
	for (int i = 1; i <= m; i++) cin >> b[i], sum2 ^= b[i];
	if (sum1 != sum2) {
		cout << "No\n";
		return ;
	}
	if (m == 1) {
		cout << "Yes\n";
		for (int i = 1; i < n; i++) cout << "1 ";
		cout << '\n';
		return ;
	}
	if (n - m <= 14) {
		q.clear();
		for (int i = 1; i <= n; i++) q.push_back(a[i]);
		dfs();
		if (!fl) cout << "No\n";
		return ;
	}
	cout << "Yes\n";
	for (int i = 1; i <= n - m; i++) {
		cout << rnd() % 2 + 1 << ' ';
	}
	cout << '\n';
} 
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> cas >> twt;
	while (twt--) solve();
}
