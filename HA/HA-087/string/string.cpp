#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N = 5050;
void Imp () {
	cout << "Impossible\n";
}
namespace Sol2 {
	int n, k, pre[N];
	string s;
	int c[N];
	vector <int> vec;
	int f[N];
	void solve () {
		cin >> n >> k;
		cin >> s;
		int tot = 0;
		memset (f, 0, sizeof f);
		if (n == 1) { Imp (); return ; }
		if (k < (n + 2) * (n - 1) / 2) { Imp (); return ; }
		for (int i = 1; ; ++i) {
			if (i <= n - 1) c[i] = (1 + i) * i / 2;
			else c[i] = (2 * i - n + 2) * (n - 1) / 2;
			if (c[i] > k) {
				tot = i - 1;
				break;
			}
		}
		f[0] = 1;
		for (int i = 1; i <= tot; ++i) {
			for (int j = 0; j + c[i] <= k; ++j) {
				if (!f[j]) continue;
				if (!f[j + c[i]] || f[j + c[i]] > f[j] + 1) f[j + c[i]] = f[j] + 1, pre[j + c[i]] = i;
			}
		}
		if (f[k]) {
			while (k) {
				int i = pre[k];
				for (int j = 1; j <= i; ++j)
					cout << 0;
				k -= c[pre[k]];
				if (k) cout << 1;
			}
			cout << '\n';
		}
		else Imp ();
	}
}
namespace Sol1 {
	int n, k;
	string s, t, ans;
	bool fans = 0;
	void Dfs (int x, int m) {
		if (fans) return ;
		if (x > m) {
			int flag = 0, cnt = 0;
			for (int i = 0; i < m; ++i) {
				int j;
				for (j = 0; i + j < m && j < n; ++j)
					if (t[i + j] != s[j]) break;
				if (j == n) flag ++;
			}
			if (!flag) return ;
			for (int i = 0; i < m; ++i) {
				int j;
				for (j = 0; i + j < m && j < n; ++j)
					if (t[i + j] != s[j]) break;
				if (j == n) cnt += n - 1;
				else {
					for (j = 0; i + j < m; ++j) {
						if (t[i + j] > s[j]) break;
						if (t[i + j] < s[j]) {
							cnt += m - (i + j);
							break;
						}
						cnt++;
					}
				}
			}
			if (cnt == k) fans = 1, ans = t;
			return ;
		}
		t.push_back ('0');
		Dfs (x + 1, m); if (fans) return ;
		t.pop_back ();
		t.push_back ('1');
		Dfs (x + 1, m); t.pop_back ();
	}
	void solve () {
		cin >> n >> k;
		cin >> s; fans = 0;
		for (int i = n; i <= 15; ++i) {
			t.clear (); 
			Dfs (1, i);
			if (fans) {
				cout << ans << '\n';
				return ;
			}
		}
		Imp ();
	}
}
int main () {
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);

	ios::sync_with_stdio (false);
	cin.tie (0); cout.tie (0);
	
	int C, T;
	cin >> C >> T;
	if (C <= 3) {
		while (T--) Sol1::solve ();
		return 0;
	}
	if (C >= 4 && C <= 6) {
		while (T--) Sol2::solve ();
		return 0;
	}
	
	return 0;
}
