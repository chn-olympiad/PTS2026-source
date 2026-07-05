#include<bits/stdc++.h>
//#define int long long
using namespace std;
int c, T;
int n, m;
int a[510], b[260];
int t[250], s;
bool check1(int x, int y) {
	s = x;
	int r = x + n - 1, tmp, _ = x - 1;
	for(int i = 1; i <= m; i++) {
		t[i] = 0;
		tmp = 0;
		if(i == y && _ >= n) return false;
		while(++_ <= r) {
			tmp ^= a[_];
			++t[i];
			if(tmp == b[i] && (t[i] == 1 && (t[i - 1] == 1 || i == y) && (_ <= n) ||
			                   t[i] != 1 && ((_ <= n && t[i] % 3 == 1) ||
			                                 (_ - t[i] + 1 > n && t[i] % 3 == 2) ||
			                                 (_ > n && _ - t[i] + 1 <= n && ((t[i] - (_ - n) - 1) % 3 + 1 - (_ - n) % 3) == 1)))) {
//				t[i] = _;
				if(_ == r || i != m) break;
			}
		}
		if(_ > r) return false;
	}
	return true;
}
bool check2(int x, int y) {
	s = x;
	int r = x, tmp, _ = x + n;
	for(int i = m; i >= 1; i--) {
		t[i] = 0;
		tmp = 0;
		if(i == y && _ <= n + 1) return false;
		while(--_ >= r) {
			tmp ^= a[_];
			++t[i];
			if(tmp == b[i] && (t[i] == 1 && (t[i + 1] == 1 || i == y)  && (_ > n) ||
			                   t[i] != 1 && ((_ > n && t[i] % 3 == 1) ||
			                                 (_ + t[i] - 1 <= n && t[i] % 3 == 2) ||
			                                 (_ <= n && _ + t[i] - 1 > n && ((t[i] - (n - _ + 1) - 1) % 3 + 1 - (n - _ + 1) % 3) == 1)))) {
//				t[i] = _;
//				cout << tmp << ' ' << (_ + t[i] - 1 <= n && t[i] % 3 == 2) << ' ';
				if(_ == r || i != 1) break;
			}
		}
		if(_ < r) return false;
	}
	return true;
}
bool flag;
int cnt;
struct node {
	int x, _;
} q[2000000];
int ql, qr;
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> T;
	while(T--) {
//		cout << ++cnt << ' ';
		cin >> n >> m;
		for(int i = 1; i <= n; i++) {
			cin >> a[i];
			a[i + n] = a[i];
		}
		for(int i = 1; i <= m; i++) {
			cin >> b[i];
		}
		flag = false;
		for(int i = 1; i <= n + 1; i++) {
			for(int j = 0; j <= m; j++) {
				if(j == 0 && i <= n) continue;
				//----------------------------------------------------------
//				cout << i << ' ' << j << ":" << endl;
				if(check1(i, j)) flag = true;
//				cout << check1(i, j) << "    ";
//				for(int __ = 1; __ <= m; __++) {
//					cout << t[__] << ' ';
//				}
//				cout << endl;
				if(check2(i, j)) flag = true;
//				cout << check2(i, j) << "    ";
//				for(int __ = 1; __ <= m; __++) {
//					cout << t[__] << ' ';
//				}
//				cout << endl;
//				cout << endl;
				if(flag) break;
			}
//			cout << endl;
//			cout << endl;
			if(flag) break;
		}
		if(flag) {
			cout << "Yes" << endl;
			for(int i = 1; i <= n - m; i++) cout << 1 << ' ';
			cout << endl;
		} else cout << "No" << endl;
	}
	return 0;
}
/*
0 4
2 2
1 2
1 2
3 2
3 4 2
6 3
7 2
3 3 5 6 1 2 8
11 3
5 3
2 3 4 5 6
6 1 1

0 1
7 3
5 6 2 2 4 4 6
6 3 0





*/
//×·ÒäÉúÈÕ¿ìÀÖ£¡
//rp++;
//_liangyi2e8_ NB


