#include <bits/stdc++.h>

using namespace std;

int c, t;
int n, k;
char s[205];
string ans;
int len = 1e9;
void dfs(int dep, string t) {
	if (dep > len + 1) return;
	if (dep > 16) return;
	if (dep > n) {
		int sum = 0;
		bool flag = 0;
		for (int i = 1, j = n, k; j < t.size(); i++, j++) {
			for (k = i; k <= j; k++) {
				if (t[k] != s[k - i + 1]) break;
			}
			if (k > j) {
				flag = 1;
				break;
			}
		}
		if (flag) {
			for (int i = 1; i < t.size(); i++) {
				for (int j = i; j < t.size(); j++) {
					for (int k = i; k <= j; k++) {
						if (t[k] != s[k - i + 1]) {
							sum += t[k] < s[k - i + 1];
							break;
						}
						if (k == j && j - i + 1 < n) sum++;
					}
				} 
			}
			if (sum == k) {
//				cout << t << '\n';
				if (t.size() - 1 < len) {
					len = t.size() - 1;
					ans = t;
				}
			}
		}
	}
	dfs(dep + 1, t + '0');
	dfs(dep + 1, t + '1');
}
int main() {
//	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout); 
	cin >> c >> t;
	while (t--) {
		cin >> n >> k;
		scanf("%s", s + 1);
		if (c <= 3) {
			len = 1e9;
			dfs(1, " ");
			if (len != 1e9) {
				for (int i = 1; i < ans.size(); i++) cout << ans[i];
				puts("");
			} else puts("Impossible");
		} else if (c <= 6) {
			ans = "";
			k -= (n * (n + 1)) / 2 - 1;
			if (k < 0) {
				puts("Impossible");
				continue;
			}
			for (int i = n + 1, cnt = n; i <= 3000; i++, cnt++) {
				if (k == 0) {
					for (int i = 1; i <= n; i++) cout << 0;
					cout << ans << '\n';
					break;
				}
				if (k >= cnt) k -= cnt, ans += '0';
				else cnt = 0, ans += '1';
			}
		} else if (c <= 9) {
			
		} else if (c <= 12) {
			
		}
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
*/
