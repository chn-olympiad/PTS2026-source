#include <bits/stdc++.h>
using namespace std;
const int maxn = 255;
int a[maxn], b[maxn], n, m, c, f;
int opt[maxn], tot;
void dfs(vector<int> a) {
//	cout << "adf" << " " << a.size() << endl;
	if(a.size() == m) {
		int cnt = 0;
		for (int i = 1; i <= m; i++)
			cnt += a[i - 1] != b[i];
		if(cnt > 0)
			return ;
		f = 1;
		cout << "Yes" << endl;
		for (int i = 1; i <= tot; i++)
			cout << opt[i] << " ";
		tot = 0; cout << endl;
		return ;
	}
	vector<int> b;
	for (int i = 2; i < a.size(); i++)
		b.push_back(a[i]);
	b.push_back(a[0] ^ a[1]);
	opt[++tot] = 1;
	dfs(b);
	if(f)
		return ;
	tot--;
	b.clear();
	b.push_back(a[a.size() - 2] ^ a[a.size() - 1]);
	for (int i = 0; i < a.size() - 2; i++)
		b.push_back(a[i]);
	opt[++tot] = 2;
	dfs(b);
	if(f)
		return ;
	tot--;
}
void solve() {
	cin >> n >> m;
	int sa = 0, sb = 0;
	for (int i = 1; i <= n; i++)
		cin >> a[i], sa ^= a[i];
	for (int i = 1; i <= m; i++)
		cin >> b[i], sb ^= b[i];
	if(n <= 16) {
		vector<int> t;
		for (int i = 1; i <= n; i++)
			t.push_back(a[i]);
		//cout << n << " asfd" << m << endl;
		f = 0;
		dfs(t);
		if(!f)
			cout << "No" << endl;
	}
	else {
		cout << (sa == sb ? "Yes" : "No") << endl;
		if(sa == sb) {
			for (int i = 1; i <= n - m; i++)
				cout << 1 << " ";
			cout << endl;
		}
		return ;
	}
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int T; cin >> c >> T;
	while(T--)
		solve();
	return 0;
}
