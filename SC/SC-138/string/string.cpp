#include <bits/stdc++.h>
using namespace std;

const int maxn = 205;

int c, T, n, k;

bool flag;

char s[maxn], t[maxn];

void dfs(int x, int len) {
	if(flag) return;
	if(x == len + 1) {
		bool o = 0;
		for(int i = 1; i + n - 1 <= len; i++) {
			o = 1;
			for(int j = 1; j <= n; j++) {
				if(s[j] != t[i + j - 1]) {
					o = 0;
					break;
				}
			}
			if(o) break;
		}
		if(!o) return;
		int cnt = 0;
		for(int l = 1; l <= len; l++) {
			for(int r = l; r <= len; r++) {
				int m = r - l + 1;
				bool vis = 0;
				for(int i = 1; i <= min(n, m); i++) {
					if(s[i] != t[l + i - 1]) {
						vis = 1;
						if(s[i] == '1') cnt++;
						break;
					}
				}
				if(!vis && n > m) cnt++;
				if(cnt > k) break;
			}
		}
		if(cnt == k) {
			flag = 1;
			for(int i = 1; i <= len; i++) cout << t[i];
			cout << "\n";
		}
		return;
	}
	t[x] = '1';
	dfs(x + 1, len);
	t[x] = '0';
	dfs(x + 1, len);
	return;
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	while(T--) {
		cin >> n >> k >> (s + 1);
		flag = 0;
		for(int len = n; len <= 15; len++) {
			dfs(1, len);
			if(flag) break;
		}
		if(!flag) cout << "Impossible\n";
	}
	return 0;
}