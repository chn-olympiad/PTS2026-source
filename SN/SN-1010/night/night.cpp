#include <bits/stdc++.h>
using namespace std;

namespace gxk {
	void main();
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	gxk::main();
	return 0;
}

// ---

#define int long long
namespace gxk {
	const int maxn = 260;
	
	int C, T, n, m, a[maxn], b[maxn];
	list <int> c;
	
	void main() {
		cin >> C >> T;
		while (T--) {
			cin >> n >> m;
			int xorr = 0;
			for (int i = 1; i <= n; i++) cin >> a[i], xorr = xorr ^ a[i];
			for (int i = 1; i <= m; i++) cin >> b[i];
			if (m == 1) {
				if (xorr == b[1]) {
					cout << "YES\n";
					for (int i = 1; i <= n - m; i++) {
						cout << "2 ";
					}
					cout << '\n';
				} else {
					cout << "NO\n";
				}
				continue;
			}
			if (n <= 16) {
				int J = (1 << n - m);
				for (int j = 0; j < J; j++) {
					for (int i = 1; i <= n; i++) {
						c.push_back(a[i]);
					}
					for (int i = 0; i < n - m; i++) {
						if (j >> i & 1) {
							int x = c.back();
							c.pop_back();
							x ^= c.back();
							c.pop_back();
							c.push_front(x);
						} else {
							int x = c.front();
							c.pop_front();
							x ^= c.front();
							c.pop_front();
							c.push_back(x);
						}
					}
					int flag = 1;
					for (int i = 1; i <= m; i++) {
						if (c.front() != b[i]) flag = 0;
						c.pop_front();
					}
					if (flag) {
						cout << "YES\n";
						for (int i = 0; i < n - m; i++) {
							cout << (j >> i & 1) + 1 << ' ';
						}
						cout << '\n';
						goto con;
					}
				}
			}
			cout << "NO\n";
			con: ;
		}
		
		return ;
	}
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
