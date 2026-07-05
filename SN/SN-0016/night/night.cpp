// SN-0016 chenquanlin xi'an gaoxindiyizhongxue
#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int C, T;
int n, m;
int a[N], b[N];
namespace s1 {
	vector<int>ans;
	int dfs(deque<int>&q, vector<int>&v) {
		if ((int)q.size() == m) {
			int tg = 1;
			for (int i = 1; i <= m; i++)
				if (b[i] != q[i - 1]) tg = 0;
			if (tg) {
				ans = v;
				return 1;
			}
			return 0;
		}
		int x = q.front(); q.pop_front();
		int y = q.front(); q.pop_front();
		v.push_back(1);
		q.push_back(x ^ y);
		if (dfs(q, v)) return 1;
		q.pop_back();
		v.pop_back();
		q.push_front(y);
		q.push_front(x);
		
		x = q.back(), q.pop_back();
		y = q.back(), q.pop_back();
		v.push_back(2);
		q.push_front(x ^ y);
		if (dfs(q, v)) return 1;
		q.pop_front();
		v.pop_back();
		q.push_back(y);
		q.push_back(x);
		
		return 0;
	}
	void main() {
		deque<int>q;
		for (int i = 1; i <= n; i++) q.push_back(a[i]);
		vector<int>v;
		if (dfs(q, v)) {
			cout << "Yes\n";
			for (int i : ans) cout << i << ' ';
			cout << '\n';
		}
		else cout << "No\n";
		ans.clear();
	}
}

namespace s3 {
	void main() {
		int s = 0;
		for (int i = 1; i <= n; i++) s ^= a[i];
		if (s != b[1]) cout << "No\n";
		else {
			cout << "Yes\n";
			for (int i = 1; i <= n - m; i++) cout << "1 ";
			cout << "\n";
		}
	}
}


int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> C >> T;
	while (T--) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >> b[i];
		if (C <= 2) s1::main();
		else if (C == 3) s3::main();
	}
	return 0;
}
