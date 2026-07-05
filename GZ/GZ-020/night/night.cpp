#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 255;
int c, T, n, m, a[N], b[N];
vector<int> ans;
deque<int> dq;

bool dfs(int k) {
	if (k == n-m+1) {
		int flag = 1;
		for (int i = 1; i <= m; ++i)
			if (b[i] != dq[i-1]) flag = 0;
		return flag;
	}
	int a, b;
	a = dq.front(), dq.pop_front();
	b = dq.front(), dq.pop_front();
	dq.push_back(a^b);
	ans.push_back(1);
	if (dfs(k+1)) return 1;
	ans.pop_back();
	dq.pop_back();
	dq.push_front(b);
	dq.push_front(a);
	a = dq.back(), dq.pop_back();
	b = dq.back(), dq.pop_back();
	dq.push_front(a^b);
	ans.push_back(2);
	if (dfs(k+1)) return 1;
	ans.pop_back();
	dq.pop_front();
	dq.push_back(b);
	dq.push_back(a);
	return 0;
}

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> T;
	while (T--) {
		cin >> n >> m;
		for (int i = 1; i <= n; ++i)
			cin >> a[i];
		for (int j = 1; j <= m; ++j)
			cin >> b[j];
		ans.clear();
		dq.clear();
		if (c <= 2) {
			for (int i = 1; i <= n; ++i)
				dq.push_back(a[i]);
			if (dfs(1)) {
				cout << "Yes" << endl;
				for (int v : ans)
					cout << v << " ";
				cout << endl;
			}
			else
				cout << "No" << endl;
		}
		if (c == 3) {
			int sum = 0;
			for (int i = 1; i <= n; ++i)
				sum ^= a[i];
			if (sum == b[1]) {
				cout << "Yes" << endl;
				for (int i = 1; i < n; ++i)
					cout << 1 << " ";
				cout << endl;
			}
			else
				cout << "No" << endl;
		}
	}
	return 0;
}
