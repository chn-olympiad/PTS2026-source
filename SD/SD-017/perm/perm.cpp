#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 10;
//int c, t, n, a[N];
int vis[N], ok, p, cnt, b[N], d[20][20];
vector<int> ans;
queue<int> res;
void init (int c, int t) {
	return;
}
//int query (int l, int r) {
//	for (int i = l; i <= r; ++i)
//		b[i - l + 1] = a[i];
//	sort(b + 1, b + r - l + 2);
//	if (b[1])
//		return 0;
//	for (int i = 2; i <= r - l + 1; ++i)
//		if (b[i] != b[i - 1] + 1)
//			return b[i - 1] + 1;
//	return b[r - l + 1] + 1;
//}
bool check (int n) {
	for (int i = 0; i < n; ++i)
		for (int j = i + 1; j <= n; ++j) {
			int res = -1;
			for (int k = i; k <= j; ++k)
				b[k - i + 1] = ans[k];
			sort(b + 1, b + j - i + 2);
			if (b[1])
				res = 0;
			if (res == -1) {
				for (int k = 2; k <= j - i + 1; ++k)
					if (b[k] != b[k - 1] + 1) {
						res = b[k - 1] + 1;
						break;
					}
				if (res == -1)
					res = b[j - i + 1] + 1;
			}
			if (res != d[i][j])
				return false;
		}
	return true;
}
void dfs (int now, int n) {
	if (ok)
		return;
	if (now > n) {
		if (check(n))
			ok = 1;
		return;
	}
	if (ans[now] || now == p) {
		dfs(now + 1, n);
		return;
	}
	for (int i = 0; i < n; ++i)
		if (!vis[i])
			vis[ans[now] = i] = 1, dfs(now + 1, n), vis[i] = ans[now] = 0;
}
vector<int> perm (int n) {
	ans.resize(n);
	for (int i = 0; i < n; ++i)
		vis[i] = 0;
	for (int i = 0; i < n; ++i) {
		if (query(i, i)) {
			vis[ans[p = i] = 0] = 1;
			break;
		}
	}
	if (!p) {
		int lst = query(0, n - 2); 
		vis[ans[n - 1] = lst] = 1;
		for (int i = n - 3; i; --i) {
			int t = query(0, i); 
			if (t == lst)
				continue;
			vis[ans[i + 1] = lst = t] = 1;
		}
		for (int i = 0; i < n; ++i)
			if (!vis[i])
				res.push(i);
		for (int i = 1; i < n; ++i)
			if (!ans[i])
				ans[i] = res.front(), res.pop();
		return ans;
	}
	if (p == n - 1) {
		int lst = query(1, n - 1); 
		vis[ans[0] = lst] = 1;
		for (int i = 2; i < n - 1; ++i) {
			int t = query(i, n - 1);  
			if (t == lst)
				continue;
			vis[ans[i - 1] = lst = t] = 1;
		}
		for (int i = 0; i < n; ++i)
			if (!vis[i])
				res.push(i);
		for (int i = 0; i < n - 1; ++i)
			if (!ans[i])
				ans[i] = res.front(), res.pop();
		return ans;
	}
	if (n <= 10) {
		for (int i = 0; i < n; ++i)
			for (int j = 0; j < n; ++j)
				d[i][j] = -1;
		d[p][p] = ok = 0;
		vis[ans[n - 1] = d[0][n - 2] = query(0, n - 2)] = 1;
		vis[ans[0] = d[1][n - 1] = query(1, n - 1)] = 1;
		for (int i = 0; i < n - 1; ++i)
			for (int j = i + 1; j < n; ++j)
				if (d[i][j] == -1)
					d[i][j] = query(i, j);
		dfs(0, n - 1);
		return ans;
	}
	int l = 0, r = n - 1;
	while (l < r) {
		int L = l, R = r, t;
		if (L != p) {
			if (!vis[t = query(L, R - 1)])
				vis[ans[R] = t] = 1, --r;
			else
				++l;		
		}
		if (R != p) {
			if (!vis[t = query(L + 1, R)])
				vis[ans[L] = t] = 1, ++l;
			else
				--r;
		}
	}
	for (int i = 0; i < n; ++i)
		if (!vis[i])
			res.push(i);
	for (int i = 0; i < n - 1; ++i)
		if (!ans[i])
			ans[i] = res.front(), res.pop();
	return ans;
}
//int main () {
//	cin >> c >> t;
//	while (t--) {
//		cin >> n;
//		for (int i = 0; i < n; ++i)
//			cin >> a[i];
//		vector<int> v = perm(n);
//		for (int i = 0; i < n; ++i)
//			cout << v[i] << " ";
//		cout << endl;
//		int yes = 1;
//		for (int i = 0; i < n; ++i)
//			if (v[i] != a[i]) {
//				yes = 0;
//				break;
//			}
//		if (yes)
//			cout << "Correct." << endl;
//		else
//			cout << "Wrong answer." << endl;
//	}
//	return 0;
//}
