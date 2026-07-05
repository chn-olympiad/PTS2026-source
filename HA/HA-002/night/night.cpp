// night

#include <bits/stdc++.h>

using namespace std;

const int N = 260;

int n, m, a[N], b[N], c[N];
deque<int> q;

bool dfs(int x) {
	if (x == n - m + 1) {
		int t = 1;
		bool ok = true;
		for (auto i : q)
			if (i != b[t++]) ok = false;
		if (ok) {
			printf("Yes\n");
			for (int i = 1; i <= n - m; i++)
				printf("%d ", c[i]);
			printf("\n");
			return true;
		}
		return false;
	}
	bool res = false;
	c[x] = 1;
	int x_1 = q.front(); q.pop_front();
	int x_2 = q.front(); q.pop_front();
	q.push_back(x_1 ^ x_2);
	res |= dfs(x + 1);
	q.pop_back();
	q.push_front(x_2); q.push_front(x_1);
	if (!res) {
		c[x] = 2;
		x_1 = q.back(); q.pop_back();
		x_2 = q.back(); q.pop_back();
		q.push_front(x_1 ^ x_2);
		res |= dfs(x + 1);
		q.pop_front();
		q.push_back(x_2); q.push_back(x_1); 
	}
	return res;
}

void solve() {
	scanf("%d%d", &n, &m);
	for (int i = 1; i <= n; i++)
		scanf("%d", &a[i]);
	for (int i = 1; i <= m; i++)
		scanf("%d", &b[i]);
	if (n == m) {
		bool ok = true;
		for (int i = 1; i <= n && ok; i++)
			ok &= a[i] == b[i];
		if (ok) printf("Yes\n\n");
		else printf("No\n");
		return;
	}
	if (n <= 16) {
		while (!q.empty()) q.pop_back();
		for (int i = 1; i <= n; i++)
			q.push_back(a[i]);
		if (!dfs(1))
			printf("No\n");
		return;
	}
	int v = 0;
	for (int i = 1; i <= n; i++) v ^= a[i];
	for (int i = 1; i <= m; i++) v ^= b[i];
	if (v) {
		printf("No\n");
		return;
	}
	printf("YES\n");
	for (int i = 1; i <= n - m; i++)
		printf("2 ");
	printf("\n");
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int exam, test;
	scanf("%d%d", &exam, &test);
	for (; test--; ) 
		solve();
	return 0;
} 
