#include <bits/stdc++.h>
#define int long long
using namespace std;
int ID, t, n, k;
string s;

namespace A {
	string ans, now;
	multiset <string> st;
	bool chk(string t) {
		st.clear();
		for (size_t i = 0; i < t.size(); ++i)
			for (int len = 1; i + len - 1 < t.size(); ++len)
				st.insert(t.substr(i, len));
		if (!st.count(s)) return 0;
		int cnt = 0;
		for (auto it = st.begin(); *it != s; ++it) ++cnt;
		return cnt == k;
	}
	void dfs(int dep, int len) {
		if (dep == len) {
			if (chk(now)) ans = now;
			return ;
		}
		now[dep] = '0';
		dfs(dep + 1, len);
		if (ans != "") return ;
		now[dep] = '1';
		dfs(dep + 1, len);
	}
	void solve() {
		ans = "";
		for (int len = 1; len <= 15; ++len) {
			now.resize(len);
			dfs(0, len);
			if (ans != "") {
				printf("%s\n", ans.c_str());
				return ;
			}
		}
		puts("Impossible");
	}
}

namespace B {
	const int N = 2010;
	bool f[N][N];
	string ans;
	bool judge() {
		for (size_t i = 0; i < s.size(); ++i)
			if (s[i] != '0')
				return 0;
		return 1;
	}
	int calc(int sz) {
		if (sz < n) return sz * (sz + 1) / 2;
		return (sz - n + 2) * (n - 1) + (n - 1) * (n - 2) / 2;
	}
	void get(int i, int j) {
		if (i == 0 && j == 0) return ;
		for (int v = 1; v < i && calc(v) <= j; ++v)
			if (f[i - v - 1][j - calc(v)]) {
				get(i - v - 1, j - calc(v));
				for (int p = 1; p <= v; ++p)
					ans += '0';
				ans += '1';
				break;
			}
	}
	void solve() {
		if (calc(n) > k) {
			puts("Impossible");
			return ;
		}
		memset(f, 0, sizeof f);
		f[0][0] = 1;
		for (int i = 1; i <= k; ++i) {
			for (int j = 1; j <= k; ++j)
				for (int v = 1; v < i && calc(v) <= j; ++v)
					f[i][j] |= f[i - v - 1][j - calc(v)];
			if (f[i][k]) {
				ans = "";
				get(i, k);
				ans.pop_back();
				printf("%s\n", ans.c_str());
				break;
			}
		}
	}
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> ID >> t;
	while (t--) {
		cin >> n >> k >> s;
		if (B::judge()) B::solve();
		else A::solve();
	}
	fclose(stdin), fclose(stdout);
	return 0;
}