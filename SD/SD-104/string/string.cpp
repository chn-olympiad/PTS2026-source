#include <bits/stdc++.h>
using namespace std;

const int maxn = 200;

int n , k , len;
string s , ans;

inline void dfs(int i , string t) {
	if (i > len) return ;
	if (i >= n) {
		bool ok = false;
		for (int j = 0; j < (int) t.size() - n + 1; j++)
			if (t.substr(j , n) == s)
				ok = true;
		if (ok) {
			int cnt = 0;
			for (int len = 1; len <= (int) t.size(); len++)
				for (int j = 0; j < (int) t.size() - len + 1; j++)
					if (t.substr(j , len) < s)
						cnt++;
			if (cnt == k)
				ans = t , len = t.size();
		}
	}
	dfs(i + 1 , t + '1');
	dfs(i + 1 , t + '0');
}

inline void solve() {
	scanf ("%d%d" , &n , &k);
	cin >> s;
	ans = "";
	len = 16;
	dfs(1 , "");
	if (len == 16) printf ("Impossible\n");
	else cout << ans << "\n";
}

int main() {
	freopen("string.in" , "r" , stdin);
	freopen("string.out" , "w" , stdout);
	int c , t;
	scanf ("%d%d" , &c , &t);
	while (t--) solve();
}

