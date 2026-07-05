#include <bits/stdc++.h>

#define int long long

#define PII pair<int, int>

#define mkp make_pair

using namespace std;

const int N = 260;

int n, m;
int a[N * 3];
int b[N];
int fnd;
vector<int> oper;

void init() {
	fnd = 0;
	oper.clear();
}

void readin() {
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) {
		cin >> a[n + i];
	}
	for (int i = 1; i <= m; ++i) {
		cin >> b[i];
	}
}

bool check(int l, int r) {
	for (int i = 1, j = l; i <= m && j <= r; ++i, ++j) {
		if (a[j] != b[i]) {
			return false;
		}
	}
	return true;
}

void dfs(int stp, int l, int r) {
	//当前区间是 l - r
	if (fnd) return;
	if (stp == n - m + 1) {
		if (check(l, r)) {
			cout << "Yes\n";
			fnd = 1;
			for (auto k : oper) {
				cout << k << " ";
			}
			cout << "\n";
		}
		return;
	}
	int fr_obj, sc_obj;
	oper.push_back(1);
	fr_obj = a[l];
	l++;
	sc_obj = a[l];
	l++;
	r++;
	a[r] = (fr_obj ^ sc_obj);
	dfs(stp + 1, l, r);
	r--;
	l--;
	a[l] = sc_obj;
	l--;
	a[l] = fr_obj;
	oper.pop_back();
	if (fnd == 1) {
		return;
	}
	oper.push_back(2);
	fr_obj = a[r];
	r--;
	sc_obj = a[r];
	r--;
	l--;
	a[l] = (fr_obj ^ sc_obj);
	dfs(stp + 1, l, r);
	l++;
	r++;
	a[r] = sc_obj;
	r++;
	a[r] = fr_obj;	
	oper.pop_back();
}

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int c, T;
	cin >> c >> T;
	while (T--) {
		init();
		readin();
		dfs(1, n + 1, n + n);
		if (fnd == 0) {
			cout << "No\n";
		}
	}
	return 0;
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

