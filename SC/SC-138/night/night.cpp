#include <bits/stdc++.h>
using namespace std;

const int maxn = 255;

int c, T, n, m, a[maxn], b[maxn], t[maxn * 3], ans[maxn];

bool flag;

void dfs(int x, int tot) {
	if(flag) return;
	if(x == tot + 1) {
		int l = n + 1, r = n + n;
		for(int i = 1; i <= n; i++) t[i + n] = a[i];
		for(int i = 1; i <= tot; i++) {
			if(ans[i] == 1) {
				t[++r] = t[l] ^ t[l + 1];
				l += 2;
			}
			else {
				t[--l] = t[r] ^ t[r - 1];
				r -= 2;
			}
		}
		bool o = 1;
		for(int i = 1; i <= m; i++) {
			if(t[l + i - 1] != b[i]) {
				o = 0;
				break;
			}
		}
		if(o) {
			flag = 1;
			cout << "Yes\n";
			for(int i = 1; i <= tot; i++) cout << ans[i] << " ";
			cout << "\n";
			return;
		}
		return;
	}
	ans[x] = 1;
	dfs(x + 1, tot);
	ans[x] = 2;
	dfs(x + 1, tot);
	return;
}

int main() {
//	freopen("night.in", "r", stdin);
//	freopen("night.out", "w", stdout);
	cin >> c >> T;
	while(T--) {
		cin >> n >> m;
		int tmp = 0;
		for(int i = 1; i <= n; i++) cin >> a[i], tmp ^= 1;
		for(int i = 1; i <= m; i++) cin >> b[i];
		if(c == 3) {
			if(tmp == b[1]) {
				cout << "Yes\n";
				for(int i = 1; i <= n - m; i++) cout << "1 ";
				cout << "\n";
			}
			else cout << "No\n";
			continue; 
		}
		flag = 0;
		dfs(1, n - m);
		if(!flag) cout << "No\n";
	}
	return 0;
}