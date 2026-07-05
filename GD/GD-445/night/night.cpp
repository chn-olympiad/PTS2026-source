#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 305;
int n, m, a[N], b[N], o[N]; bool flag;
void chk() {
	deque <int> q;
	for (int i = 1; i <= n; i++) q.push_back(a[i]);
	for (int i = 1; i <= n - m; i++) {
		if (o[i] == 1) {
			int x = q.front(); q.pop_front();
			int y = q.front(); q.pop_front();
			q.push_back(x ^ y);
		} else {
			int x = q.back(); q.pop_back();
			int y = q.back(); q.pop_back();
			q.push_front(x ^ y);
		}
	} int i = 0; bool qwq = true; 
	for (int x : q) qwq &= x == b[++i];
	if (qwq) {
		cout << "Yes\n";
		for (int i = 1; i <= n - m; i++) cout << o[i] << ' '; cout << '\n';
		flag = true;
	}
}
void dfs(int i) {
	if (flag) return;
	if (i == n - m) return chk();
	o[i + 1] = 1; dfs(i + 1); o[i + 1] = 2; dfs(i + 1);
}
void solve1() {
	flag = false; dfs(0);
	if (!flag) cout << "No\n";
}
void solve2() {
	int azusa = 0;
	for (int i = 1; i <= n; i++) azusa ^= a[i];
	if (azusa == b[1]) {
		cout << "Yes\n";
		for (int i = 1; i <= n - 1; i++) cout << "1 ";
		cout << '\n';
	} else cout << "No\n";
}

signed main() {
	freopen("night.in", "r", stdin); freopen("night.out", "w", stdout);
//	freopen("night.txt", "r", stdin); freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(nullptr);
	int _, T; for (cin >> _ >> T; T--; ) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >> b[i];
		if (_ <= 2) solve1();
		else solve2();
	}
	return 0;
}
/*

*/
