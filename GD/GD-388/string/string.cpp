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

void get_str(char *s) {
	int tot = 0;
	char c = getchar();
	while (c != '1' && c != '0')
		c = getchar();
	while (c == '1' || c == '0')
		s[++ tot] = c, c = getchar();
}

int c, T;
int n, k;
char s[520];
int q[520 * 3], h, t;
string ans;

int check() {
	int cnt = 0;
	for (int l = h; l <= t; l ++ )
		for (int r = l; r <= t; r ++ ) {
			string tt = "", tmp = " ";
			for (int k = l; k <= r; k ++ )
				tmp[0] = q[k] + '0', tt += tmp;
			cnt += (tt < (s + 1));
		}
	return cnt;
}

void dfs() {
	int cnt = check();
	if (cnt == k) {
		if (t - h + 1 < (int)ans.size() || ans == "Impossible") {
			ans = "";
			string tmp = " ";
			for (int i = h; i <= t; i ++ )
				tmp[0] = q[i] + '0', ans += tmp;
		}
		return;
	}
	if (cnt > k)
		return;
	q[-- h] = 0, dfs();q[h] = 1, dfs(), h ++ ;
	q[++ t] = 0, dfs();q[t] = 1, dfs(), t -- ;
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	c = read(), T = read();
	while (T -- ) {
		n = read(), k = read();
		get_str(s);
		bool ok = true;
		for (int i = 1; i <= n; i ++ )
			if (s[i] != '0') {
				ok = false;
				break;
			}
		if (ok) {
			puts("Impossible");
			continue;
		}
		ans = "Impossible";
		h = 500, t = 499;
		for (int i = 1; i <= n; i ++ )
			q[++ t] = s[i] - '0';
		dfs();
		cout << ans << endl;
	}
	return 0;
}
