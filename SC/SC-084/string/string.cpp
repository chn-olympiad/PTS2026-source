#include <bits/stdc++.h>
using namespace std;
const int maxn = 210;
char s[maxn];
int snum, t[maxn], n, k;
bool check(int siz) {
	int cnt = 0, con = 0;
	for (int i = 0; i < siz; i++)
		for (int j = i; j < siz; j++) {
			if (j - i + 1 < n && t[j] == s[j - i] - '0') cnt++;
			if (t[j] < s[j - i] - '0') {
				cnt += siz - j;
				break;
			}
			if (t[j] > s[j - i] - '0') break;
			if (j - i + 1 == n) {
				if (t[j] == s[j - i] - '0') con = 1;
				break;
			}
		}
	return cnt == k && con;
}
bool make_num(int siz) {
	for (int i = 0; i < (1 << siz); i++) {
		for (int j = 0; (1 << j) < (1 << siz); j++)
			t[j] = (i >> j) & 1;
		if (check(siz)) return 1;
	}
	return 0;
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, T;
	scanf("%d%d", &c, &T);
	while (T--) {
		snum = 0;
		scanf("%d%d %s", &n, &k, s);
		if (c <= 3) {
			bool sol = 0;
			for (int i = n; i <= 15; i++)
				if (make_num(i)) {
					sol = 1;
					for (int j = 0; j < i; j++) printf("%d", t[j]);
					puts("");
					break;
				}
			if (!sol) puts("Impossible");
		}
	}
	return 0;
}