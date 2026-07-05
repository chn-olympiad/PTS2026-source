#include <bits/stdc++.h>
#define int long long
#define rep(i, l, r) for (int i = (l); i <= (r); ++ i)
#define per(i, l, r) for (int i = (l); i >= (r); -- i)
using namespace std;
int C, T, n, m;
bool flag;
list <int> a, b, ans;
stack <int> stk;
void transform1() {
	const int tmp = a.front();
	a.pop_front();
	stk.push(tmp);
	a.push_back(tmp ^ a.front());
	stk.push(a.front());
	a.pop_front();
	ans.push_back(1);
}
void restore1() {
	a.pop_back();
	a.push_front(stk.top());
	stk.pop();
	a.push_front(stk.top());
	stk.pop();
	ans.pop_back();
}
void transform2() {
	const int tmp = a.back();
	a.pop_back();
	stk.push(tmp);
	a.push_front(tmp ^ a.back());
	stk.push(a.back());
	a.pop_back();
	ans.push_back(2);
}
void restore2() {
	a.pop_front();
	a.push_back(stk.top());
	stk.pop();
	a.push_back(stk.top());
	stk.pop();
	ans.pop_back();
}
void dfs() {
	if (a.size() == b.size()) {
		if (a == b) {
			flag = true;
			cout << "Yes\n";
			for (const auto i : ans) {
				cout << i << ' ';
			}
			cout << '\n';
		}
		return;
	}
	transform1();
	dfs();
	if (flag) {
		return;
	}
	restore1();
	transform2();
	dfs();
	if (flag) {
		return;
	}
	restore2();
}
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin >> C >> T;
	while (T --) {
		cin >> n >> m;
		flag = false;
		a.clear();
		b.clear();
		ans.clear();
		rep(i, 1, n) {
			int t; cin >> t;
			a.push_back(t);
		}
		rep(i, 1, m) {
			int t; cin >> t;
			b.push_back(t);
		}
		dfs();
		if (!flag) {
			cout << "No\n";
		}
	}
	return 0;
}
