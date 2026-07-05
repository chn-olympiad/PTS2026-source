#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int M = 250 + 10;
ll a[M], b[M];
int n, m, c, t;
bool ans;

void dfs(int step, deque < int > now, vector < int > opt) {
	if (step > n - m) {
		vector < int > vec; auto tmp = now;
		while (!tmp.empty()) {
			vec.push_back(tmp.front());
			tmp.pop_front();
		}
		bool flag = 1;
		for (int i = 0; i < (int)vec.size(); i ++) {
			if (b[i + 1] != vec[i]) {
				flag = 0;
				break ;
			}
		}
		if (flag) {
			ans = 1;
			cout << "Yes\n";
			for (auto x : opt) cout << x << " ";
			cout << "\n";
		}
		return ;
	}
	auto tmp = now; auto optnow = opt;
	int x1 = tmp.front(); tmp.pop_front(); int x2 = tmp.front(); tmp.pop_front();
	tmp.push_back(x1 ^ x2); optnow.push_back(1);
	dfs(step + 1, tmp, optnow);
	if (ans) return ;
	tmp = now; optnow = opt;
	x1 = tmp.back(); tmp.pop_back(); x2 = tmp.back(); tmp.pop_back();
	tmp.push_front(x1 ^ x2); optnow.push_back(2);
	dfs(step + 1, tmp, optnow);
}

void solve() {
	cin >> n >> m; ans = 0;
	for (int i = 1; i <= n; i ++) cin >> a[i];
	for (int i = 1; i <= m; i ++) cin >> b[i];
	deque < int > f; for (int i = 1; i <= n; i ++) f.push_back(a[i]);
	vector < int > lstans;
	dfs(1, f, lstans);
	if (!ans) cout << "No\n";
}

int main() {
	
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	cin >> c >> t;
	while (t --) solve();
	
	return 0;
}
