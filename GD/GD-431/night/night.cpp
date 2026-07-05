#include <bits/stdc++.h>
using namespace std;

int c, t, n, m, flag;
int a[255], b[255], ta[255], s[255];
void init() {
	flag = 0;
	memset(a, 0, sizeof a);
	memset(b, 0, sizeof b);
	memset(ta, 0, sizeof ta);
	memset(s, 0, sizeof s);
}
void dfs(int k) {
	if (k == n-m) {
		for (int i = 1; i <= n; i++) ta[i] = a[i];
		int cur = n;
		for (int i = 1; i <= k; i++) {
			if (s[i] == 1) {
				ta[cur+1] = ta[1]^ta[2];
				for (int j = 3; j <= cur+1; j++) ta[j-2] = ta[j];
				cur--;
			}
			if (s[i] == 2) {
				ta[0] = ta[cur-1]^ta[cur];
				for (int j = cur-2; j >= 0; j--) ta[j+1] = ta[j]; 
				cur--;
			}
		}
		int f = 1;
		for (int i = 1; i <= m; i++) {
			if (ta[i] != b[i]) {
				f = 0;
				break;
			}
		}
		if (f) flag = 1;
		return ;
	}
	if (flag) return ;
	s[k+1] = 1;
	dfs(k+1);
	if (flag) return ;
	s[k+1] = 2;
	dfs(k+1);
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> c >> t;
	while (t--) {
		init();
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >> b[i];
		if (c <= 2) {
			flag = 0;
			dfs(0);
			if (flag) {
				cout << "Yes" << '\n';
				for (int i = 1; i <= n-m; i++) cout << s[i] << ' ';
				cout << '\n';
			} 
			else cout << "No" << '\n';
		}
	}	
	return 0;
}
