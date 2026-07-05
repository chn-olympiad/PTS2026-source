#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
	int n, m; cin >> n >> m;
	if(n <= 16) {
		vector<int> a(n + 1), b(m + 1);
		for(int i = 1; i <= n; i++) cin >> a[i];
		for(int i = 1; i <= m; i++) cin >> b[i];
		for(int i = 0; i < (1 << n - m); i++){
			vector<int> ans; deque<int> dq;
			for(int i = 1; i <= n; i++) dq.push_back(a[i]);
			for(int j = 0; j < n - m; j++)
				if(i & (1 << j)) { 
					int x = dq.front(); dq.pop_front();
					int y = dq.front(); dq.pop_front();
					dq.push_back(x ^ y); ans.push_back(1);
				} else {
					int x = dq.back(); dq.pop_back();
					int y = dq.back(); dq.pop_back();
					dq.push_front(x ^ y); ans.push_back(2);
				}
			vector<int> temp;
			while(!dq.empty()) {
				temp.push_back(dq.front()); dq.pop_front();
			}
			bool flag = 1;
			for(int i = 0; i < m; i++)
				if(b[i + 1] != temp[i]) flag = 0;
			if(flag) {
				cout << "Yes\n";
				for(auto x : ans) cout << x << ' ';
				cout << '\n'; return;
			}
		} cout << "No\n";
	} else if(m == 1) {
		int x = 0, y;
		for(int i = 1; i <= n; i++) {
			int p; cin >> p;
			x ^= p;
		} cin >> y;
		if(x == y) {
			cout << "Yes\n";
			for(int i = 1; i < n; i++)
				cout << 1 << " \n"[i == n - 1];
		} else cout << "No\n";
	} else if(m == 2) {
		vector<int> a(n + 1), b(m + 1);
		for(int i = 1; i <= n; i++) cin >> a[i];
		for(int i = 1; i <= m; i++) cin >> b[i];
		vector<int> pre(n + 1);
		for(int i = 1; i <= n; i++) pre[i] = pre[i - 1] ^ a[i];
		auto get = [&](int l, int r) -> int { return pre[r] ^ pre[l - 1]; };
		for(int i = 0; i <= n; i++)
			for(int j = i + 1; j <= n + 1; j++) {
				if((get(1, i) ^ get(j, n)) == b[1] && (get(i + 1, j - 1) == b[2])) {
					cout << "Yes\n";
					for(int _ = 1; _ <= n - m; _++)
						cout << 2 << ' ';
					cout << '\n'; return;
				}
			}
		cout << "No\n";
	}
}

signed main() {
	ios::sync_with_stdio(false);
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int t = 1;
	cin >> t >> t;
	while(t--) {
		solve();
	}
	return 0;
}