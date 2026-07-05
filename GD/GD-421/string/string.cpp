#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;
using ldb = long double;

const int N = 3005, inf = 1e9;
int c, t, n, k, f[N], g[N], h[N];
string s, in;

bool check(int x) {
//	x = 2;
	s.resize(x);
	for (int i = 0; i < (1 << x); ++i) {
//		int i = 1;
		for (int j = 0; j < x; ++j)
			s[j] = '0' + ((i >> j) & 1);
		bool flag = 0;
		int cnt = 0;
//		cout << s << '\n';
		for (int l = 0; l < x; ++l)
			for (int r = l; r < x; ++r) {
				string tmp = s.substr(l, r - l + 1);
//				cout << x << ' ' << l << ' ' << r << ' ' << tmp << '\n';
				if (tmp == in) flag = 1;
				else if (tmp < in) ++cnt;
			}
//		cout << flag << ' ' << cnt << '\n';
		if (flag && cnt == k) return 1;
	}
	return 0;
}

vector<int> ans;

int calc(int x) {
	if (x < n) return x * (x + 1) / 2;
	else return n * (n - 1) / 2 + (x - (n - 1)) * (n - 1);
}

void dfs(int x) {
	ans.push_back(h[x]);
	dfs(g[x]);
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	f[0] = 0;
	cin >> c >> t;
	while (t--) {
		cin >> n >> k >> in;
		if (c <= 3) {
			bool flag = 0;
			for (int i = n; i <= 15; ++i)
				if (check(i)) {
					cout << s << '\n';
					flag = 1;
					break;
				}
			if (!flag) cout << "Impossible\n";
		} else if (c <= 6) {
			memset(f, 63, sizeof f);
			f[0] = 0;
			for (int i = 0; i <= k; ++i) {
				for (int j = 1; i + calc(j) <= k; ++j)
					if (f[i] + 1 + j <= f[i + calc(j)]) {
						f[i + calc(j)] = f[i] + 1 + j;
						h[i + calc(j)] = j;
						g[i + calc(j)] = i;
					}
			}
			int res = inf, id = 0;
			for (int i = n; calc(i) <= k; ++i)
				if (i + 1 + f[k - calc(i)] < res) {
					res = i + 1 + f[k - calc(i)];
					id = i;
				}
			if (res == inf) cout << "Impossible\n";
			else {
				cout << '\n';
//				ans.push_back(i);
//				dfs(k - calc(i));
//				for (int i = 0; i < ans.size(); ++i) {
//					for (int j = 1; j <= ans[i]; ++j) cout << '0';
//					if (i != ans.size() - 1) cout << '1';
//				}
			}
		} else if (c <= 9) {
			
		}
	}
	return 0;
}
