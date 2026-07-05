#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 20;
int c, T, n, k;
char s[N], t[N];

int cmp(int l, int r) {
	int m = r-l+1;
	for (int i = 1; i <= min(m, n); ++i)
		if (s[i] != t[l+i-1])
			return t[l+i-1] > s[i] ? 1 : -1;
	if (m > n) return 1;
	if (m < n) return -1;
	return 0;
}
bool check(int len) {
	int cnt = 0, sam = 0;
	for (int l = 1; l <= len; ++l)
		for (int r = l; r <= len; ++r) {
			int c = cmp(l, r);
			if (c == -1) cnt++;
			if (c == 0) sam = 1;
			if (c == 1) break;
		}
	return cnt == k && sam;
}
bool dfs(int i, int len) {
	if (i == len+1)
		return check(len);
	t[i] = '0';
	if (dfs(i+1, len))
		return 1;
	t[i] = '1';
	if (dfs(i+1, len))
		return 1;
	t[i] = '\0';
	return 0;
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	while (T--) {
		cin >> n >> k >> (s+1);
		if (c <= 3) {
			int m = 0;
			for (int len = n; len <= 15; ++len)
				if (dfs(1, len)) {
					m = len;
					break;
				}
			if (m) {
				for (int i = 1; i <= m; ++i)
					cout << t[i];
				cout << endl;
			}
			else {
				cout << "Impossible";
				cout << endl;
			}
		}
	}
	return 0;
}
