#include <algorithm>
#include <iostream>
#include <cstdio>
#include <vector>
#include <queue>
#include <cmath>
#include <map>
#define LL long long
#define int long long

using namespace std;

int read() {
	int k = 0, kk = 1;
	char c = getchar();
	while (c < '0' || c > '9') {
		if (c == '-')
			kk = -1;
		c = getchar();
	}
	while ('0' <= c && c <= '9') {
		k = k * 10 + c - '0';
		c = getchar();
	}
	return k * kk;
}

void write(int x) {
	if (x < 0)
		putchar('-'), x = -x;
	int st[52], top = 0;
	while (x)
		st[++ top] = x % 10, x /= 10;
	do {
		putchar(st[top -- ] + '0');
	} while (top);
}

const int N = 520;

int c, T;
int n, m;
int a[N], b[N];
int q[N * 3], h, t;
bool pd;
vector<int> ans;

void dfs(int cnt, vector<int> v) {
	if (cnt == 0) {
		bool ok = true;
		for (int i = 1; i <= m; i ++ )
			if (q[h + i - 1] != b[i]) {
				ok = false;
				break;
			}
		if (ok) {
			pd = true;
			ans = v;
		}
		return;
	}
	
	if (pd)
		return;
	int x = q[h ++ ], y = q[h ++ ];
	q[++ t] = x ^ y;
	v.push_back(1);
	dfs(cnt - 1, v);
	q[-- h] = y, q[-- h] = x, t -- , v.pop_back();
	
	if (pd)
		return;
	x = q[t -- ], y = q[t -- ];
	q[-- h] = x ^ y;
	v.push_back(2);
	dfs(cnt - 1, v);
	q[++ t] = y, q[++ t] = x, h ++ , v.pop_back();
}

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	c = read(), T = read();
	while (T -- ) {
		n = read(), m = read();
		for (int i = 1; i <= n; i ++ )
			a[i] = read();
		for (int i = 1; i <= m; i ++ )
			b[i] = read();
		if (n == m) {
			bool ok = true;
			for (int i = 1; i <= n; i ++ )
				if (a[i] != b[i]) {
					ok = false;
					break;
				}
			puts(ok? "Yes\n" : "No");
			continue;
		} else if (m == 1) {
			int cnt = 0;
			for (int i = 1; i <= n; i ++ )
				cnt ^= a[i];
			if (cnt == b[1]) {
				puts("Yes");
				for (int i = 1; i < n; i ++ )
					putchar('1'), putchar(' ');
				putchar('\n');
			} else
				puts("No");
			continue;
		}
		h = n, t = n - 1, pd = false;
		for (int i = 1; i <= n; i ++ )
			q[++ t] = a[i];
		vector<int> tmp;
		dfs(n - m, tmp);
		if (pd) {
			puts("Yes");
			for (int x : ans)
				write(x), putchar(' ');
			putchar('\n');
		} else
			puts("No");
	}
	return 0;
}
