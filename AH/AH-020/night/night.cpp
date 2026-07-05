#include<bits/stdc++.h>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define irep(i, r, l) for (int i = r; i >= l; --i)
using namespace std;


const int N = 50;

int a[N], b[N], tmp[3 * N];

bool check (int lcur, int rcur) {
	rep (i, lcur, rcur) if (tmp[i] != b[i - lcur + 1]) return false;
	return true;
}

int main () {
	freopen ("night.in", "r", stdin);
	freopen ("night.out", "w", stdout);
	int c, T, n, m, len, lcur, rcur;
	bool flag;
	cin >> c >> T;
	if (c <= 2) {
		while (T--) {
			cin >> n >> m, len = n - m, flag = false;
			rep (i, 1, n) cin >> a[i];
			rep (i, 1, m) cin >> b[i];
			if (n == m) {
				lcur = n + 1, rcur = 2 * n;
				rep (j, 1, n) tmp[j + n] = a[j];
				if (check (lcur, rcur)) cout << "Yes" << endl << endl;
				else cout << "No" << endl;
				continue;
			}
			rep (i, 0, (1 << len) - 1) {
				lcur = n + 1, rcur = 2 * n;
				rep (j, 1, n) tmp[j + n] = a[j];
				rep (j, 0, len - 1) {
					if ((i >> j) & 1) tmp[lcur - 1] = tmp[rcur] ^ tmp[rcur - 1], --lcur, rcur -= 2;
					else tmp[rcur + 1] = tmp[lcur] ^ tmp[lcur + 1], lcur += 2, ++rcur;
				}
				if (check (lcur, rcur)) {
					cout << "Yes" << endl;
					rep (j, 0, len - 1) cout << ((i >> j) & 1) + 1 << " ";
					cout << endl, flag = true;
					break;
				}
			}
			if (!flag) cout << "No" << endl;
		} 
	}
	return 0;
}
