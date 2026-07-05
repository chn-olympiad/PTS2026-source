#include <bits/stdc++.h>
using namespace std;

inline long long read(void) {
	long long x = 0, f = 1; char c = getchar();
	while (c < '0' || c > '9') {
		if (c == '-') f = -1;
		c = getchar();
	}
	while (c >= '0' && c <= '9') x = (x << 1) + (x << 3) + c - 48, c = getchar();
	return x * f;
}

long long c, t, n, k;
string s, b, ans;

void dfs (long long x) {
	if (ans != "" && x >= ans. size()) return;
	bool flag = 0;
	long long sum = 0;
	for (int i = 0; i < x; i++) {
		for (int j = i; j < x; j++) {
			if (b. substr(i, j - i + 1) == s) flag = 1;
			else if (b. substr(i, j - i + 1) < s) sum++;
		}
	}
	if (sum == k && flag) {
		ans = b. substr(0, x);
		return;
	}
	if (x == 15) {
		return;
	}
	b[x] = '0';
	dfs(x + 1);
	b[x] = '1';
	dfs(x + 1);
}

int main(void) {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	c = read(), t = read();
	b = "                 ";
	while (t--) {
		n = read(), k = read();
		cin >> s;
		ans = "";
		dfs(0);
		if (ans == "") puts("Impossible");
		else cout << ans << endl;
	}
	return 0;
}
