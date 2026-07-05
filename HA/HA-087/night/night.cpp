#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N = 1e5 + 10;
int n, m;
namespace Sol1 {
	int a[N], b[N], ans, c[N];
	vector <int> opt;
	deque <int> q;
	void Dfs (int p) {
		if (p > n - m) {
			int tot = 0;
			while (!q.empty ()) c[++tot] = q.front (), q.pop_front ();
			for (int i = 1; i <= m; ++i) q.push_back (c[i]);
			for (int i = 1; i <= m; ++i)
				if (c[i] != b[i]) return ;
			ans = 1;
			return ;
		}
		int x = q.front (); q.pop_front ();
		int y = q.front (); q.pop_front ();
		q.push_back (x ^ y);
		opt.push_back (1); Dfs (p + 1);
		if (ans) return ;
		opt.pop_back (); q.pop_back ();
		q.push_front (y); q.push_front (x);
		
		x = q.back (); q.pop_back ();
		y = q.back (); q.pop_back ();
		q.push_front (x ^ y);
		opt.push_back (2); Dfs (p + 1);
		if (ans) return ;
		opt.pop_back (); q.pop_front ();
		q.push_back (y); q.push_back (x);
	}
	int cnt = 0;
	void solve () {
		cin >> n >> m; ans = 0;
		for (int i = 1; i <= n; ++i) cin >> a[i];
		for (int i = 1; i <= m; ++i) cin >> b[i];
		
		if (n == m) {
			for (int i = 1; i <= n; ++i)
				if (a[i] != b[i]) {
					cout << "No\n";
					return ;
				}
			cout << "Yes\n\n";
			return ;
		}
		q.clear (); opt.clear ();
		for (int i = 1; i <= n; ++i) q.push_back (a[i]);
		Dfs (1);
		if (!ans) cout << "No\n";
		else {
			cout << "Yes\n";
			for (auto i : opt) cout << i << ' ';
			cout << '\n';
		}
	}
}
int main () {
	freopen ("night.in", "r", stdin);
	freopen ("night.out", "w", stdout);

	ios::sync_with_stdio (false);
	cin.tie (0); cout.tie (0);

	int C, T;
	cin >> C >> T;
	if (C <= 2) {
		while (T--) Sol1::solve ();
		return 0; 
	}
	return 0;
}
