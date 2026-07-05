#include <bits/stdc++.h>
#define rep(i, l, r) for (int i = l; i <= (r); ++i)
#define req(i, l, r) for (int i = l; i < (r); ++i)
#define per(i, r, l) for (int i = r; i >= (l); --i)
#define qer(i, r, l) for (int i = r; i > (l); --i)
using namespace std;
const int N = 205;
int c, T, n, k, mlen;
bool s[N], b[N], ans[N];
void dfs1(int len, int cnt) {
	if (len >= mlen || len > 15) return;
	b[len] = 0;
	int t2 = cnt;
	rep(i, 1, len) {
		bool flag = true;
		int limit = min(len, i + n - 1);
		rep(j, i, limit) {
			if (s[j - i + 1] < b[j]) {
				flag = false;
				break;
			} else if (b[j] < s[j - i + 1]) break;
			else if (j == limit && j - i + 1 == n) flag = false;
		}
		t2 += flag;
	}
	// if (len == 6 && !b[1] && b[2] && b[3] && b[4] && !b[5] && !b[6])
	// 	cout << t2 << 'X';
	if (t2 < k) dfs1(len + 1, t2);
	else if (t2 == k) {
		bool flag = false;
		rep(i, 1, len) if (b[i] == s[1]) {
			flag = true;
			rep(j, i + 1, len) if (b[j] != s[j - i + 1]) {
				flag = false;
				break;
			}
			if (flag) break;
		}
		if (flag) {
			mlen = len;
			rep(i, 1, len) ans[i] = b[i];
			return;
		} else dfs1(len + 1, t2);
	}
	t2 = cnt;
	b[len] = 1;
	rep(i, 1, len) {
		bool flag = true;
		int limit = min(len, i + n - 1);
		rep(j, i, limit) {
			if (s[j - i + 1] < b[j]) {
				flag = false;
				break;
			} else if (b[j] < s[j - i + 1]) break;
			else if (j == limit && j - i + 1 == n) flag = false;
		}
		t2 += flag;
	}
	// if (len == 2) cout << b[1] << b[2] << ':' << t2 << 'X';
	if (t2 < k) dfs1(len + 1, t2);
	else if (t2 == k) {
		bool flag = false;
		rep(i, 1, len) if (b[i] == s[1]) {
			flag = true;
			rep(j, i + 1, len) if (b[j] != s[j - i + 1]) {
				flag = false;
				break;
			}
			if (flag) break;
		}
		if (flag) {
			mlen = len;
			// cout << mlen << ':' << t2 << ' ' << k << 'k';
			rep(i, 1, len) ans[i] = b[i];
		} else dfs1(len + 1, t2);
		return;
	}
}
void solve1() {
	mlen = 1e9;
	dfs1(1, 0);
	if (mlen == 1e9) printf("Impossible\n");
	else {
		rep(i, 1, mlen) putchar(ans[i] + '0');
		putchar('\n');
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &c, &T);
	while (T--) {
		scanf("%d%d", &n, &k);
		rep(i, 1, n) scanf("%1d", &s[i]);
		if (n == 1 && !s[1]) {
			printf("Impossible\n");
			continue;
		}
		bool flag = true;
		rep(i, 1, n) flag &= !s[i];
		solve1();
	}
	return 0;
}
/*
g++ string.cpp -o string -std=c++14 -O2
ulimit -s 256000000
*/