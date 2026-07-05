#include <bits/stdc++.h>
using namespace std;
struct node {
	int l, r;
};
bool fl;
vector<node> v;
vector<int> v1, v2, ans;
int c, t, n, m, s, a[255], b[255];
void dfs(vector<int> v1, vector<int> v2) {
	if(fl || v1.size() < v2.size())
		return;
	if(v1.size() == v2.size()) {
		if(v1 == v2) {
			fl = 1, cout << "Yes\n";
			for(int i : ans)
				cout << i << ' ';
			cout << '\n';
		}
		return;
	}
	vector<int> b(v1.begin() + 2, v1.end());
	ans.push_back(1), b.push_back(v1[0] ^ v1[1]), dfs(b, v2), ans.pop_back();
	if(fl)
		return;
	ans.push_back(2), b = {v1.back() ^ v1[v1.size() - 2]};
	for(int i = 0; i < v1.size() - 2; i++)
		b.push_back(v1[i]);
	return dfs(b, v2), ans.pop_back();
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> t;
	while(t--) {
		cin >> n >> m, s = fl = 0, ans.clear(), v.clear(), v1.clear(), v2.clear();
		for(int i = 1; i <= n; i++)
			cin >> a[i], s ^= a[i];
		for(int i = 1; i <= m; i++)
			cin >> b[i], s ^= b[i];
		if(s) {
			cout << "No\n";
			goto f;
		}
		if(m == 1) {
			while(n > m)
				ans.push_back(1), n--;
			cout << "Yes\n";
			for(int i : ans)
				cout << i << ' ';
			cout << '\n';
			goto f;
		}
		if(c > 6 && c < 12) {
			int p = 4, q = 4;
			while(q <= m && a[p] == b[q])
				p++, q++;
			if(q > m) {
				for(int i = p; i <= n; i++)
					s ^= a[i];
				if(s || (n - p + 1) % 3)
					cout << "No\n";
				else {
					cout << "Yes\n";
					for(int i = n - p + 1; i; i -= 3)
						ans.push_back(2), ans.push_back(2), ans.push_back(1);
					for(int i : ans)
						cout << i << ' ';
					cout << '\n';
				}
				goto f;
			}
			int c = 0, last = p;
			while(p <= n) {
				s ^= a[p++], c++;
				if(c > 3 && (c % 3 == 1) && s == b[q])
					v.push_back({last, p - 1}), last = p, s = c = 0, q++;
			}
			if(c || q <= m)
				cout << "No\n";
			else {
				cout << "Yes\n";
				for(int i = v.size() - 1; ~i; i--) {
					int l = v[i].l, r = v[i].r;
					for(int j = r - l + 1; j > 4; j -= 3)
						ans.push_back(2), ans.push_back(2), ans.push_back(1);
					ans.push_back(2), ans.push_back(2);
				}
				for(auto i : v)
					ans.push_back(1);
				for(int i : ans)
					cout << i << ' ';
				cout << '\n';
			}
			goto f;
		}
		for(int i = 1; i <= n; i++)
			v1.push_back(a[i]);
		for(int i = 1; i <= m; i++)
			v2.push_back(b[i]);
		dfs(v1, v2);
		if(!fl)
			cout << "No\n";
		f:;
	}
	return 0;
}