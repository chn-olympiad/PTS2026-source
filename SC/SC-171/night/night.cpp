#include<bits/stdc++.h>
#define nmf(i,s,e) for(int i=s;i<=e;i++)
#define ref(i,s,e) for(int i=s;i>=e;i--)
using namespace std;
typedef long long LL;
typedef unsigned long long uLL;
int n, m;
int a[5005];
int b[5005], l, r;
vector<int> ans;
bool dfs() {
	if (r - l + 1 == n) {
		nmf(i, 1, n) {
			if (b[l + i - 1] != a[i])return 0;
		}
		cout << "Yes\n";
		nmf(i, 1, m - n)cout << ans[i - 1] << ' ';
		cout << endl;
		return 1;
	}
	int x = b[l], y = b[l + 1];
	l = l + 2, b[++r] = x ^ y;
	ans.push_back(1);
	if (dfs())return 1;
	ans.pop_back();
	l = l - 2, b[l] = x, b[l + 1] = y, r--;

	x = b[r - 1], y = b[r];
	r = r - 2, b[--l] = x ^ y;
	ans.push_back(2);
	if (dfs())return 1;
	ans.pop_back();
	r = r + 2, b[r - 1] = x, b[r] = y, l++;
	return 0;
}
void solve() {
	ans.clear();
	cin >> m >> n;
	nmf(i, m + 1, m + m) cin >> b[i];
	nmf(i, 1, n)cin >> a[i];
	if (n == 1) {
		int v = 0;
		nmf(i, m + 1, m + m)v ^= b[i];
		if (v == a[1]) {
			nmf(j, 1, n - 1)cout << "1 ";
			cout << '\n';
		} else {
			cout << "No\n";
		}
		return;
	}
	l = m + 1, r = m + m;
	if (!dfs()) {
		cout << "No\n";
	}
	return;
}
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, T;
	cin >> c >> T;
	while (T--) {
		solve();
	}
	return 0;
}