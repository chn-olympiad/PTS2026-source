#include <bits/stdc++.h>
using namespace std;
int c, t, n, m, a[305], b[305];
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	while(t--) {
		cin >> n >> m;
		for(int i = 1; i <= n; ++i) {
			cin >> a[i];
		}
		for(int i = 1; i <= m; ++i) {
			cin >> b[i];
		}
		if(n - m <= 16) {
			int fg = 1;
			for(int i = 0; i < (1 << (n - m)); ++i) {
				deque <int> dq;
				for(int j = 1; j <= n; ++j) {
					dq.push_back(a[j]);
				}
				for(int j = 1; j <= n - m; ++j) {
					if(i & (1 << (j - 1))) {
						int u = dq.back();
						dq.pop_back();
						int v = dq.back();
						dq.pop_back();
						dq.push_front(u ^ v);
					}
					else {
						int u = dq.front();
						dq.pop_front();
						int v = dq.front();
						dq.pop_front();
						dq.push_back(u ^ v);
					}
				}
				int ff = 1;
				for(int j = 1; j <= m; ++j) {
					int u = dq.front();
					if(u != b[j]) {
						ff = 0;
					}
					dq.pop_front();
				}
				if(ff) {
					cout << "Yes" << endl;
					for(int j = 1; j <= n - m; ++j) {
						if(i & (1 << (j - 1))) {
							cout << 2 << " ";
						}
						else {
							cout << 1 << " ";
						}
					}
					cout << endl;
					fg = 0;
					break;
				}
			}
			if(fg) {
				cout << "No" << endl;
			}
		}
		else if(m == 1) {
			int xx = 0;
			for(int i = 1; i <= n; ++i) {
				xx ^= a[i];
			}
			if(xx != b[1]) {
				cout << "No" << endl;
			}
			else {
				cout << "Yes" << endl;
				for(int j = 1; j <= n - m; ++j) {
					cout << 1 << " ";
				}
				cout << endl;
			}
		}
		else if(m == 2) {
			int xx = 0;
			for(int i = 1; i <= n; ++i) {
				xx ^= a[i];
			}
			if(xx != b[1] ^ b[2]) {
				cout << "No" << endl;
			}
			else {
				xx = 0;
				for(int i = 1; i <= m; ++i) {
					xx ^= a[i];
				}
				int l = 0, r = 0;
				for(int i = 1; i <= n; ++i) {
					if(xx == b[1]) {
						l = i;
						r = i + m - 1;
					}
					xx ^= a[i];
					xx ^= a[i + m];
				}
				if(l == 0) {
					cout << "No" << endl;
				}
				else {
					cout << "Yes" << endl;
					for(int i = 1; i <= n - m; ++i) {
						cout << 1 << " ";
					}
					cout << endl;
				}
			}
		}
	}
	return 0;
}