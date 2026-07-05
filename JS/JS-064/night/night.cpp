#include <bits/stdc++.h>
using namespace std;

#define ll long long

const ll N = 256;
ll cid, tc, n, m, a[N], b[N], f[N], ok, ans[N], cur[N];
deque<ll> q;

void input() {
	cin >> n >> m;
	for (ll i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (ll i = 1; i <= m; i++) {
		cin >> b[i];
	}
}

void dfs(ll u) {
	if (u == n - m + 1) {
		if (ok == 1) {
			return;
		}
		ll ff = 1;
		for (ll i = 1; i <= m; i++) {
			cur[i] = q.front();
			q.pop_front();
			if (cur[i] != b[i]) {
				ff = 0;
			}
		}
		for (ll i = 1; i <= m; i++) {
			q.push_back(cur[i]);
		}
		if (ff) {
			ok = 1;
			for (ll i = 1; i <= n - m; i++) {
				ans[i] = f[i];
			}
		}
		return;
	}
	ll x, y;
	f[u] = 1;
	x = q.front();
	q.pop_front();
	y = q.front();
	q.pop_front();
	q.push_back(x ^ y);
	dfs(u + 1);
	q.push_front(y);
	q.push_front(x);
	q.pop_back();
	f[u] = 2;
	x = q.back();
	q.pop_back();
	y = q.back();
	q.pop_back();
	q.push_front(x ^ y);
	dfs(u + 1);
	q.push_back(y);
	q.push_back(x);
	q.pop_front();
}

void solve1() {
	ok = -1;
	while (!q.empty()) {
		q.pop_back();
	}
	for (ll i = 1; i <= n; i++) {
		q.push_back(a[i]);
	}
	dfs(1ll);
	if (ok == -1) {
		cout << "No\n";
	} else {
		cout << "Yes\n";
		for (ll i = 1; i <= n - m; i++) {
			cout << ans[i] << " ";
		}
		cout << "\n";
	}
}

void solve2() {
	ll sum = 0;
	for (ll i = 1; i <= n; i++) {
		sum ^= a[i];
	}
	if (sum != b[1]) {
		cout << "No\n";
	} else {
		cout << "Yes\n";
		for (ll i = 1; i <= n - m; i++) {
			cout << "1 ";
		}
		cout << "\n";
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> cid >> tc;
	while (tc--) {
		input();
		if (n <= 16) {
			solve1();
		} else if (m == 1) {
			solve2();
		}
	}
	return 0;
}