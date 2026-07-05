#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned ll;
using db = double;
using ldb = long db;

const int N = 3e4 + 5;
int len, a[N], ansl[N], ansr[N], p;
bool f;
vector<int> res;

//int query(int l, int r) {
//	assert(l <= r);
//	set<int> st;
//	for (int i = l; i <= r; ++i)
//		st.insert(a[i]);
////	for (int x : st) cout << x << ' ';
////	cout << '\n';
//	for (int i = 0; i <= len; ++i)
//		if (st.lower_bound(i) == st.end() || *st.lower_bound(i) != i)
//			return i;
//	return -1;
//}

void init(int c, int t) {
	if (9 <= c && c <= 10) f = 1;
}

int get_zero() {
	int l = 0, r = len - 1, res = -1;
//	cout << l << ' ' << r << '\n';
	while (l <= r) {
		int mid = (l + r) >> 1;
//		cout << mid << '\n';
		int ans = query(mid, len - 1);
//		cout << mid << ' ' << ans << '\n';
		if (ans > 0) res = mid, l = mid + 1;
		else r = mid - 1;
	}
	return res;
}

vector<int> perm(int n) {
	fill(ansl, ansl + n + 2, 0);
	fill(ansr, ansr + n + 2, 0);
	res.resize(n);
	len = n;
	if (!f) p = get_zero();
	else p = 0;
//	cout << p << '\n';
	for (int i = p; i < len; ++i)
		ansr[i] = query(0, i);
	for (int i = 0; i <= p; ++i)
		if (!ansl[i])
			ansl[i] = query(i, len - 1);
//	for (int i = 0; i < n; ++i) cout << ansl[i] << ' ';
//	cout << '\n';
//	for (int i = 0; i < n; ++i) cout << ansr[i] << ' ';
//	cout << '\n';
	set<int> s;
	int l = p, r = p;
	res[p] = 0;
	for (int i = 1; i < n; ++i) {
		bool f1 = ansl[l] > i, f2 = ansr[r] > i;
		if (f1 && f2) {
			res[*s.begin()] = i;
			s.erase(s.begin());
		} else if (f1) {
			++r;
			while (ansr[r] == ansr[r - 1]) {
				s.insert(r);
				++r;
			}
			res[r] = i;
		} else if (f2) {
			--l;
			while (ansl[l] == ansl[l + 1]) {
				s.insert(l);
				--l;
			}
			res[l] = i;
		}
	}
	return res;
}

//int main() {
////	freopen("perm2.in", "r", stdin);
////	freopen("perm.out", "w", stdout);
//	int c, t;
//	cin >> c >> t;
//	init(c, t);
//	while (t--) {
//		int n;
//		cin >> n;
//		cout << n << '\n';
//		for (int i = 0; i < n; ++i) cin >> a[i];
////		len = n;
////		cout << query(0, 5) << '\n';
//		vector<int> ans = perm(n);
//		for (int x : ans) cout << x << ' ';
//		cout << '\n';
//	}
//	return 0;
//}
/*
0 1
6
4 2 3 5 0 1

9 1
6
0 1 2 3 4 5
*/
