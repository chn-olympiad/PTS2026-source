#include <bits/stdc++.h>
using namespace std;
const int N = 250;
int cas, T;
int n, m, a[N + 10], b[N + 10];
namespace sub1 {
	void init() {
		cin >> n >> m;
		for(int i = 1; i <= n; i++) cin >> a[i];
		for(int i = 1; i <= m; i++) cin >> b[i];

		if(n == m) {
			for(int i = 1; i <= n; i++)
				if(a[i] != b[i]) {
					cout << "No\n";
					return ;
				}
			cout << "Yes\n\n";
			return ;
		}

		for(int S = 0; S < (1 << (n - m)); S++) {
			deque <int> que;
			for(int i = 1; i <= n; i++) que.push_back(a[i]);
			for(int i = 0; i < (n - m); i++) {
				if(!((S >> i) & 1)) {
					int a = que.front(); que.pop_front();
					int b = que.front(); que.pop_front();
					que.push_back(a ^ b);
				}
				else {
					int a = que.back(); que.pop_back();
					int b = que.back(); que.pop_back();
					que.push_front(a ^ b);
				}
			}

			bool flag = 0;
			for(int i = 1; i <= m; i++) {
				int w = que.front(); que.pop_front();
				if(w != b[i]) {
					flag = 1;
					break;
				}
			}
			if(!flag) {
				cout << "Yes\n";
				for(int i = 0; i < (n - m); i++)
					cout << ((S >> i) & 1) + 1 << ' ';
				cout << '\n';
				return ;
			}
		}
		cout << "No\n";
	}
	void solve() {
		while(T--) init();
	}
}
namespace sub3 {
	void init() {
		cin >> n >> m;
		int sum = 0;
		for(int i = 1; i <= n; i++) cin >> a[i], sum ^= a[i];
		int x; cin >> x;
		if(sum == x) {
			cout << "Yes\n";
			for(int i = 1; i < n; i++)
				cout << "1 ";
			cout << '\n';
			return ;
		}
		else cout << "No\n";
	}
	void solve() {
		while(T--) init();
	}
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> cas >> T;
	if(cas <= 2) sub1::solve();
	else if(cas == 3) sub3::solve();
}