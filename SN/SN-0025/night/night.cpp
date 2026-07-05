#include <bits/stdc++.h>
//#define int long long
using namespace std;
using ll = long long;


namespace A {
	deque<int> a;
	vector<int> ans, b;
	int n, m;
	
	bool dfs(int i) {
		if (i == n - m + 1) {
			for (int i=0; i<m; ++i) if (a[i] != b[i]) return 0;
			return 1;
		}
		int x, y;
		
		x = a[0], y = a[1];
		a.pop_front(); a.pop_front();
		a.push_back(x ^ y);
		ans[i] = 1;
		if (dfs(i + 1)) return 1;
		a.pop_back();
		a.push_front(y); a.push_front(x);
		
		x = a[a.size()-1], y = a[a.size()-2];
		a.pop_back(); a.pop_back();
		a.push_front(x ^ y);
		ans[i] = 2;
		if (dfs(i + 1)) return 1;
		a.pop_front();
		a.push_back(y); a.push_back(x);
		
		return 0; 
	}
	
	void solve() {
		a.clear(); b.clear();
		cin >> n >> m;
		ans.resize(n-m+1);
		for (int i=1; i<=n; ++i) {
			int x; cin >> x;
			a.push_back(x);
		}
		for (int i=1; i<=m; ++i) {
			int x; cin >> x;
			b.push_back(x);
		}
		if (dfs(1)) {
			cout << "Yes\n";
			for (int i=1; i<=n-m; ++i) cout << ans[i] << ' ';
			cout << '\n';
		} else {
			cout << "No\n";
		}
	}
	
}

namespace B {
	void solve() {
		int n, m;
		cin >> n >> m;
		int x = 0;
		for (int i=1; i<=n; ++i) {
			int y; cin >> y;
			x ^= y;
		}
		int t; cin >> t;
		if (t == x) {
			cout << "Yes\n";
			for (int i=1; i<=n-m; ++i) cout << 1 << ' ';
			cout << '\n';
		} else {
			cout << "No\n";
		}
	}
}

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c, T;
	cin >> c >> T;
	if (c == 1 || c == 2) {
		while (T--) {
			A::solve();
		}
	} else if (c == 3) {
		while (T--) {
			B::solve();
		}
	}
	return 0;
}

