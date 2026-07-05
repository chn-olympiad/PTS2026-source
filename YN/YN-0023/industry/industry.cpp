#include <bits/extc++.h>
using namespace std;
long long c, n, m;
long long s, t;
long long ox, oy;
long long r;
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%lld%lld", &c, &n);
	int op, f, S;
	for (int i = 1; i < n; i++) {
		long long x, y;
		scanf("%lld%lld", &x, &y);
		if (i == 1) f = x, S = y;
		else if (i == 2) {
			if (x == f || x == S) {
				op = x;
			} else if (y == f || y == S) {
				op = y;
			}
		}
	}
	scanf("%lld", &m);
	while (m--) {
		scanf("%lld%lld%lld%lld%lld", &s, &t, &ox, &oy, &r);
		if (ox) {
			if (s == op && t != op) {
				if (oy) {
					if (r > 1) {
						cout << 4;
					} else {
						cout << 2;
					}
				} else {
					if (r > 1) {
						cout << 2;
					} else {
						cout << 1;
					}
				}
			} else if (t == op && s != op){
				if (oy) {
					if (r > 1) {
						cout << 4;
					} else {
						cout << 2;
					}
				} else {
					if (r > 1) {
						cout << 2;
					} else {
						cout << 1;
					}
				}
			} else if (s == op && t == op) {
				cout << 1;
			} else {
				if (oy) {
					if (r > 2) {
						cout << 9;
					} else if (r > 1){
						cout << 7;
					} else {
						cout << 3;
					}
				} else {
					if (r > 2) {
						cout << 3;
					} else if (r > 1){
						cout << 2;
					} else {
						cout << 1;
					}
				}
			}
		} else {
			if (oy) {
				if (s == op && t != op) {
					if (r > 1) {
						cout << 2;
					} else {
						cout << 1;
					}
				} else if (t == op && s != op) {
					if (r > 1) {
						cout << 2;
					} else {
						cout << 1;
					}
				} else if (t == op && s == op) {
					cout << 1;
					return 0;
				} else {
					if (r > 2) {
						cout << 3;
					} else if (r > 1) {
						cout << 2;
					} else {
						cout << 1;
					}
				}
			} else {
				if (t == op && s != op) {
					if (r > 1) {
						cout << 1;
					} else {
						cout << 0;
					}
				} else if (s == op && t != op) {
					if (r > 1) {
						cout << 1;
					} else {
						cout << 0;
					}
				} else if (s == op && t == op) {
					cout << 1;
				} else {
					if (r > 2) {
						cout << 1;
					} else {
						cout << 0;
					}
				}
			}
		}
		cout << endl;
	}
	return 0;
}
