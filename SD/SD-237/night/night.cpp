#include <bits/stdc++.h>
#define SZ(x) (int)(x).size()
#define ALL(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;

const int MAXN = 255;
int n, m;
deque<int> a, b;
bool ok;
vector<int> ans;

void dfs() {
	if (SZ(a) == SZ(b)) {
		if (a == b) ok = true;
		return;
	}
	int x = a.front();
	a.pop_front();
	int y = a.front();
	a.pop_front();
	a.push_back(x ^ y);
	ans.push_back(1);
	dfs();
	if (ok) return;
	a.push_front(y);
	a.push_front(x);
	a.pop_back();
	ans.pop_back();
	
	x = a.back();
	a.pop_back();
	y = a.back();
	a.pop_back();
	a.push_front(x ^ y);
	ans.push_back(2);
	dfs();
	if (ok) return;
	a.push_back(y);
	a.push_back(x);
	a.pop_front();
	ans.pop_back();
}

void solve() {
	cin >> n >> m;
	a.clear();
	b.clear();
	for (int i = 1; i <= n; i++) {
		int x;
		cin >> x;
		a.push_back(x);
	}
	for (int i = 1; i <= m; i++) {
		int x;
		cin >> x;
		b.push_back(x);
	}
	ok = false;
	ans.clear();
	dfs();
	if (ok) {
		cout << "Yes\n";
		for (auto it : ans) {
			cout << it << " ";
		}
		cout << "\n";
	}
	else {
		cout << "No\n";
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr);
	int c, t;
	cin >> c >> t;
	while (t--) solve();
}
