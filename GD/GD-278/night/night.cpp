#include <bits/stdc++.h>
#define int long long
using namespace std;

int c, t, n, m, flag, a[1010], b[1010], now[1010], ans[1010];
deque<int> q;
void dfs (int pos) {
	if (flag)
		return;
	if (q.size() == m) {
		int i = 1, ok = true;
		for (int x : q) {
			if (x != b[i]) {
				ok = false;
				break;
			}
			i++;
		}
		if (ok) {
			flag = true;
			for (int i = 1; i <= n - m; i++)
				ans[i] = now[i];
		}
		return;
	}
	now[pos] = 1;
	int x = q.front();
	q.pop_front();
	int y = q.front();
	q.pop_front();
	q.push_back (x ^ y);
	dfs (pos + 1);
	q.push_front (y);
	q.push_front (x);
	q.pop_back();
	if (q.size() > 2) {
		now[pos] = 2;
		int y = q.back();
		q.pop_back();
		int x = q.back();
		q.pop_back();
		q.push_front (x ^ y);
		dfs (pos + 1);
		q.push_back (x);
		q.push_back (y);
		q.pop_front();
	}
}
int yes() {
	printf ("Yes\n");
	for (int i = 1; i <= n - m; i++)
		printf ("1 ");
	printf ("\n");
	return true;
}
int no() {
	printf ("No\n");
	return false;
}
int check2 (int x, int y) {
	if (n % 3 == 0) {
		if (x % 3 == 2 && y % 3 == 0 || x % 3 == 0 && y % 3 == 0)
			return yes();
		else
			return false;
	} else if (n % 3 == 1) {
		if (x % 3 == 1 && y % 3 == 2 || x % 3 == 2 && y % 3 == 2)
			return yes();
		else
			return false;
	} else {
		if (x % 3 == 0 && y % 3 == 1 || x % 3 == 1 && y % 3 == 1)
			return yes();
		else
			return false;
	}
}
void solve2() {
	for (int x = 1; x <= n; x++)
		for (int y = x, s = 0; y < n + x; y++) {
			s ^= a[y];
			if (s == b[1])
				if (check2 (x, y - x + 1))
					return;
		}
	printf ("No\n");
}
signed main() {
	freopen ("night.in", "r", stdin);
	freopen ("night.out", "w", stdout);
	scanf ("%lld%lld", &c, &t);
	while (t--) {
		scanf ("%lld%lld", &n, &m);
		for (int i = 1; i <= n; i++)
			scanf ("%lld", &a[i]);
		for (int i = 1; i <= m; i++)
			scanf ("%lld", &b[i]);
		if (n <= 16) {
			q.clear();
			for (int i = 1; i <= n; i++)
				q.push_back (a[i]);
			flag = false;
			dfs (1);
			if (flag) {
				printf ("Yes\n");
				for (int i = 1; i <= n - m; i++)
					printf ("%lld ", ans[i]);
				printf ("\n");
			} else
				printf ("No\n");
			continue;
		}
		if (m == 1) {
			int s = 0;
			for (int i = 1; i <= n; i++)
				s ^= a[i];
			if (s == b[1]) {
				printf ("Yes\n");
				for (int i = 1; i <= n - m; i++)
					printf ("1 ");
				printf ("\n");
			} else
				printf ("No\n");
			continue;
		}
		if (m == 2)
			solve2();
	}
	return 0;
}


