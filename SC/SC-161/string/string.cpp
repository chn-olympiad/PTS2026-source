#include <bits/stdc++.h>
using namespace std;

const int N = 205, K = 3005, inf = 1e9;
int n, m;
string s;
int dp[K];

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, t;
	cin >> c >> t;
	while (t--) {
		cin >> n >> m >> s;
		if(c <= 3) {
			bool t = 0;
			for (int i = n; i <= 15; i++) {
				for (int j = 0; j < (1 << i); ++j) {
					int c1 = 0, c2 = 0;
					for (int l = 0; l < i; ++l) {
						string t = "";
						for (int r = l; r < i; ++r) {
							t += char((bool)(j & (1 << r)) + '0');
							if(t < s) {
								c1 ++;
							}
							if(t == s)c2 ++;
						}
					}
					if(c1 == m && c2) {
						t = 1;
						for (int k = 0; k < i; ++k)cout << char((bool)(j & (1 << k)) + '0');
						cout << '\n';
						break;
					}
				}
				if(t)break;
			}
			if(!t)cout << "Impossible\n";
			continue;
		}
		if(4 <= c && c <= 6) {
			if(m < n * (n + 1) / 2) {
				cout << "Impossible\n";
				continue;
			}
			for (int i = 1; i <= m; i++)dp[i] = inf;
			for (int i = 1; i <= m; i++) {
				for (int j = 1; j <= i; ++j) {
					int t = i - j * (j + 1) / 2;
					if(t < 0)break;
					if(dp[t] != inf)dp[i] = min(dp[i], dp[t] + j + 1);
				}
			}
			int g = 0;
			dp[m] = inf;
			for (int j = 1; j <= m; j++) {
				int t = m - j * (j + 1) / 2;
				if(j < n)continue;
				if(t < 0)break;
				if(dp[t] != inf && dp[t] + j + 1 < dp[m])dp[m] = min(dp[m], dp[t] + j + 1), g = j;
			}
			if(g == 0) {
				cout << "Impossible\n";
				continue;
			}
			m -= g * (g + 1) / 2;
			vector<int> p;
			p.clear();
			while(m) {
				for (int j = 1; j <= m; ++j) {
					int t = m - j * (j + 1) / 2;
					if(dp[m] == dp[t] + j + 1) {
						p.push_back(j);
						m = t;
						break;
					}
				}
			}
			for (int i : p) {
				for (int j = 0; j < i; ++j)cout<<'0';
				cout<<'1';
			}
			for (int j = 0; j < g; ++j)cout<<'0';
		}
	}
	return 0;
}