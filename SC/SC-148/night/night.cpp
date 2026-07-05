#include <bits/stdc++.h>
using namespace std;
const int N = 760;
int a[N], b[N], n, m;
namespace Sub1{
	int tmp[N];
	void solve() {
		cin >> n >> m;
		for(int i = 1; i <= n; i++) cin >> a[i];
		for(int i = 1; i <= m; i++) cin >> b[i];
		int t = n - m;
		for(int s = 0; s < (1 << t); s++) {
			for(int i = n + 1; i <= 2 * n; i++) {
				tmp[i] = a[i - n];
			}
			int l = n + 1, r = 2 * n;
			for(int j = 0; j < t; j++) {
				int op = (s >> j) & 1;
				if(op == 0) {
					r++;
					tmp[r] = tmp[l] ^ tmp[l + 1];
					l += 2;
				}
				else {
					l--, tmp[l] = tmp[r] ^ tmp[r - 1];
					r -= 2;
				}
			}
			bool flag = 1;
			for(int i = l; i <= r; i++) {
				if(tmp[i] != b[i - l + 1]) {
					flag = 0;
					break;
				}
			}
			if(flag == 1) {
				cout << "Yes\n";
				for(int i = 0; i < t; i++) {
					int op = (s >> i) & 1;
					cout << op + 1 << " ";
				}
				cout << "\n";
				return;
			}
		}
		cout << "No\n";
		return;
	}
}

namespace Sub2{
	void solve() {
		cin >> n >> m;
		int r = 0;
		for(int i = 1; i <= n; i++) {
			int x; cin >> x;
			r = r ^ x;
		}
		cin >> b[1];
		if(r == b[1]) {
			cout << "Yes\n";
			for(int i = 1; i <= n - 1; i++) {
				cout << 0 << " ";
			}
			cout <<"\n";
		}
		else {
			cout << "No\n";
		}
		return;
	}
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
	int id, T;
	cin >> id >> T;
	if(id >= 1 && id <= 2) {
		while(T--) Sub1::solve();
		return 0;
	}
	else if(id == 3) {
		while(T--) Sub2::solve();
	}
    return 0;
}