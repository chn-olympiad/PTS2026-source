#include<bits/stdc++.h>
using namespace std;
#define rep(i,j,k) for(int i=(j);i<=(k);i++)
#define per(i,j,k) for(int i=(j);i>=(k);i--)
inline int read();
const int N = 1e5 + 10;
int c, t, n, m, a[N], b[N];
vector<int> v;
bool dfs(int l, int r) {
	if (r - l + 1 == m) {
		bool flag = true;
		rep(i, 5000, m + 5000 - 1) {
			if (a[l + i - 5000] != b[i]) {
				flag = false;
				break;
			}
		}
		return flag;
	}
	int x = a[l], y = a[l + 1];
	a[r + 1] = x ^ y;
	v.push_back(1);
	if (dfs(l + 2, r + 1)) return true;
	a[l] = x, a[l + 1] = y, a[r + 1] = 0;
	v.pop_back();

	x = a[r], y = a[r - 1];
	a[l - 1] = x ^ y;
	v.push_back(2);
	if (dfs(l - 1, r - 2)) return true;
	a[r] = x, a[r - 1] = y, a[l - 1] = 0;
	v.pop_back();

	return false;
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	c = read(), t = read();
	while (t--) {
		v.clear();
		n = read(), m = read();
		rep(i, 5000, 5000 + n - 1) a[i] = read();
		rep(i, 5000, 5000 + m - 1) b[i] = read();
		if (dfs(5000, 5000 + n - 1)) {
			puts("Yes");
			for (auto i : v) cout << i << ' ';
			cout << endl;
		} else {
			puts("No");
		}
	}
	return 0;
}
inline int read() {
	int f = 1, w = 0, ch = getchar();
	for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = -1;
	for (; isdigit(ch); ch = getchar()) w = w * 10 + (ch ^ 48);
	return f * w;
}
