#include<bits/stdc++.h>
using namespace std;

#define x first
#define y second
#define pb push_back
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define ll long long
#define vec vector

const int MAXN = 2e4 + 5, mod = 998244353;
int n, k;
string s;
namespace sub1 {
	bool f = 0; 
	string ans = "Impossible";
	void dfs(int i, int len, string S) {
		if (f) return ;
		if (i > len) {
			bool g = 0;
			for (int l = 0; l + n - 1 < len; ++l) {
				if (S.substr(l, n) == s) {
					g = 1; break;
				}
			}
			if (!g) return ;
			int cnt = 0;
			for (int l = 0; l < len; ++l) {
				for (int r = l; r < len; ++r) {
					string sub = S.substr(l, r - l + 1);
					if (sub < s) ++cnt;
				}
			}
			if (cnt == k) {
				f = 1; ans = S; return ;
			}
			return ;
		}
		if (!f) dfs(i + 1, len, S + '0');
		if (!f) dfs(i + 1, len, S + '1');
	}
	void solve() {
		f = 0;
		ans = "Impossible";
		for (int len = n; len <= 15; ++len) {
			dfs(1, len, "");
			if (f) break;
		}
		cout << ans << '\n';
	}	
};
namespace sub2 {
	int g[MAXN];
	string sg[MAXN], num0[MAXN];
	void solve() {
		int sum = (1 + n) * n / 2 - 1;
		if (sum > k) 
			cout << "Impossible\n";
		else if (sum == k) 
			cout << s << '\n';
		else {
			memset(g, 0x3f, sizeof g);
			g[0] = 0, num0[0] = "", sg[0] = "";
			for (int i = 1; i < n; ++i) num0[i] = num0[i - 1] + "0";
			for (int i = 1; i < n; ++i) {
				for (int j = k; j >= (1 + i) * i / 2; --j) {
					int p = j - (1 + i) * i / 2;
					if (g[p] + (1 + i) < g[j]) {
						g[j] = g[p] + (1 + i);
						sg[j] = sg[p] + '1';
						sg[j] += num0[i];
					}
				}
			}
			int len = n, ans = 1e9;
			string S = ""; 
			while (1) {
				if (len + g[k - sum] <= ans) {
					ans = len + g[k - sum];
					S = s + sg[k - sum];
				}
				if (sum + n - 1 <= k) {
					sum += n - 1, ++len; s += '0';
				} else 	
					break;
			}
			cout << S << '\n';
		} 
	}	
};

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	int c, t; cin >> c >> t;
	while (t--) {
		cin >> n >> k >> s;
		if (c <= 3) {
			sub1::solve();
		} else if (c >= 4 && c <= 6) {
			sub2::solve();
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

4 2
7 2000
0000000
6 2000
000000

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
