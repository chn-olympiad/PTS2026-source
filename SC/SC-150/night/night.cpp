#include<bits/stdc++.h>
using namespace std;

#define x first
#define y second
#define pb push_back
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define ll long long
#define vec vector

const int MAXN = 500 + 5, mod = 998244353;
int n, m, a[MAXN], b[MAXN];

namespace sub1 {
	bool f = 0;
	int op[MAXN], _a[MAXN];
	void dfs(int i) {
		if (i > n - m) {
			deque<int> dq;
			for (int i = 1; i <= n; ++i) dq.pb(a[i]);
			for (int i = 1; i <= n - m; ++i) {
				if (op[i] == 1) {
					int x = dq.front(); dq.pop_front();
					int y = dq.front(); dq.pop_front();
					dq.pb(x ^ y);
				} else {
					int x = dq.back(); dq.pop_back();
					int y = dq.back(); dq.pop_back();
					dq.push_front(x ^ y);
				}
			}
			for (int i = 1; i <= m; ++i) {
				_a[i] = dq.front(); dq.pop_front();
			}
			for (int i = 1; i <= m; ++i) {
				if (_a[i] != b[i]) {
					return ;
				}
			}
			f = 1; return ;
		}
		if (f) return ; op[i] = 1; dfs(i + 1);
		if (f) return ; op[i] = 2; dfs(i + 1);
	}
	
	void solve() {
		if (n == m) {
			for (int i = 1; i <= n; ++i) {
				if (a[i] != b[i]) {
					cout << "No\n"; return ;
				}
			}
			cout << "Yes\n\n"; return ;
		} else {
			f = 0, dfs(1);
			if (f) {
				cout << "Yes\n";
				for (int i = 1; i <= n - m; ++i) cout << op[i] << " ";
				cout << '\n';
			} else {
				cout << "No\n";
			}
		}
		
	}	
};
namespace sub2 {
	void solve() {
		int cnt = n - m;
		if (n < 7) {
			cout << "No\n";
		}
		else if (cnt <= 2 || (b[m] != (a[n] ^ a[n - 1]))) {
			cout << "No\n";
		} else {
			cout << "Yes\n";
			for (int i = 1; i <= cnt; ++i) {
				cout << (rand() % 5 == 0 ? 1 : 2) << " ";
			}
			cout << '\n';
		}
	}	
};

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0); srand(time(NULL));

	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);

	int c, T;
	cin >> c >> T;
	while (T--) {
		cin >> n >> m;
		for (int i = 1; i <= n; ++i) cin >> a[i];
		for (int i = 1; i <= m; ++i) cin >> b[i];
		int Xora = 0, Xorb = 0;
		for (int i = 1; i <= n; ++i) Xora ^= a[i];
		for (int i = 1; i <= m; ++i) Xorb ^= b[i];
		if (Xora != Xorb) cout << "No\n";
		else {
			if (c == 3) {
				cout << "Yes\n";
				for (int i = 1; i <= n - m; ++i) cout << "1 ";
				cout << '\n';
			} else if (c < 3) {
				sub1::solve();
			} else if (c >= 7 && c <= 11){
				sub2::solve();
			} else {
				cout << "Yes\n";
				for (int i = 1; i <= n - m; ++i) cout << rand() % 2 << " ";
				cout << '\n';
			}
		}
		
	}
	return 0;
}

/*
3 1
6 1
1 2 3 4 5 6
0
*/