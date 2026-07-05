#include <bits/stdc++.h>
#define N 114514
using namespace std;
int c, t, n, m, ans[N];
bool ok;
deque <int> a, b;
void dfs(int pos) {
//	cout << pos << '\n';
	if(ok) return;
	if(pos == m) {
		if(a == b) {
			cout << "YES" << '\n';
			for(int i = 1; i <= n - m; i++) cout << ans[i] << ' '; cout << '\n';
			ok = 1;
		}
		return;
	}
	ans[n - pos + 1] = 1;
	int t1 = a.front(); a.pop_front();
	int t2 = a.front(); a.pop_front();
	a.push_back(t1 ^ t2);
	dfs(pos - 1);
	if(ok) return;
	a.pop_back(); a.push_front(t2); a.push_front(t1);
	ans[n - pos + 1] = 2;
	t1 = a.back(); a.pop_back();
	t2 = a.back(); a.pop_back();
	a.push_front(t1 ^ t2);
	dfs(pos - 1);
	a.pop_front(); a.push_back(t2); a.push_back(t1);
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	while(t--) {
		ok = 0;
		cin >> n >> m;
		a.clear(); b.clear();
		for(int i = 1; i <= n; i++) {
			int tmp; cin >> tmp;
			a.push_back(tmp);
		}
		for(int i = 1; i <= m; i++) {
			int tmp; cin >> tmp;
			b.push_back(tmp);
		}
		dfs(n);
		if(!ok) cout << "NO\n";
	}
}
/*
0 1
6 1
1 2 3 4 5 6
0
*/
