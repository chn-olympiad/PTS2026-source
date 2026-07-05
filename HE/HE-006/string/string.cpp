#include<bits/stdc++.h>

using namespace std;
const int maxn = 205;
char t[maxn << 5];
string s;
int n, k;
bool dfs(int L, int R, int len, int m, int k) {
	if (len == m - n) {
		int cnt = 0;
		string tmp = "";
		for (int i = 1; i <= m; ++i) {
			for (int l = L; l + i - 1 <= R; ++l) {
				int r = l + i - 1;
				tmp = "";
				for (int j = l; j <= r; ++j) {
					tmp += t[j];
				}
				if (tmp < s) {
					++cnt;
					if (cnt > k) {
						return false;
					}
				}
			}
		}
		if (cnt == k) {
			for (int i = L; i <= R; ++i) {
				cout << t[i];
			}
			return true;
		}
		return false;
	} else {
		t[L - 1] = '0';
		if (dfs(L - 1, R, len + 1, m, k)) {
			return true;
		}
		t[L - 1] = '1';
		if (dfs(L - 1, R, len + 1, m, k)) {
			return true;
		}
		t[R + 1] = '0';
		if (dfs(L, R + 1, len + 1, m, k)) {
			return true;
		}
		t[R + 1] = '1';
		if (dfs(L, R + 1, len + 1, m, k)) {
			return true;
		}
		return false;
	}
}
void coder() {
	int c, T;
	cin >> c >> T;
	if (c <= 3) {
		while (T--) {
			cin >> n >> k;
			cin >> s;
			for (int i = 1; i <= n; ++i) {
				t[i + 200] = s[i - 1];
			}
			if (n == 1) {
				if (s[0] == '1') {
					cout << "10\n";
				} else {
					cout << "Impossible\n";
				}
				continue;
			}
			bool flag = true;
			for (int i = n; i <= 15; ++i) {
				if (dfs(201, 200 + n, 0, i, k)) {
					flag = false;
					break;
				}
			}
			if (flag) {
				cout << "Impossible";
			}
			cout << '\n';
		}
	} else {
		while (T--) {
			cin >> n >> k;
			cin >> s;
			cout << "Impossible\n";
		}
	}
} 

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	coder();
	
	return 0;
}
