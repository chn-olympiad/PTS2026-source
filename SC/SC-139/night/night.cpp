#include <bits/stdc++.h>
using namespace std;
int ID, t, n, m, out;
list <int> a, b;
vector <int> seq;

void dfs(int dep) {
	if (dep == n - m) {
		auto it1 = a.begin(), it2 = b.begin();
		while (it1 != a.end() && it2 != b.end()) {
			if (*it1 != *it2)
				return ;
			++it1, ++it2;
		}
		out = 1;
		for (int op : seq) printf("%d ", op);
		puts("");
		return ;
	}
	int v1, v2;
	seq.push_back(2);
	v1 = a.back();
	a.pop_back();
	v2 = a.back();
	a.pop_back();
	a.push_front(v1 ^ v2);
	dfs(dep + 1);
	a.pop_front();
	a.push_back(v2);
	a.push_back(v1);
	seq.pop_back();
	if (out) return ;
	seq.push_back(1);
	v1 = a.front();
	a.pop_front();
	v2 = a.front();
	a.pop_front();
	a.push_back(v1 ^ v2);
	dfs(dep + 1);
	a.pop_back();
	a.push_front(v2);
	a.push_front(v1);
	seq.pop_back();
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> ID >> t;
	while (t--) {
		a.clear(), b.clear();
		out = 0;
		cin >> n >> m;
		int sa = 0, sb = 0;
		for (int i = 1; i <= n; ++i) {
			int val;
			cin >> val;
			sa ^= val;
			a.push_back(val);
		}
		for (int i = 1; i <= m; ++i) {
			int val;
			cin >> val;
			sb ^= val;
			b.push_back(val);
		}
		if (sa != sb) {
			puts("No");
			continue;
		}
		puts("Yes");
		dfs(0);
	}
	fclose(stdin), fclose(stdout);
	return 0;
}