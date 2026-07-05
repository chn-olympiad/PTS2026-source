#include<bits/stdc++.h>
#define double long double
#define itn int
#define pii pair<int,int>
#define fi first
#define se second
#define el cout<<"\n"
//#define int long long
using namespace std;
const int N = 260;
int c, T, n, m, a[N], b[N], f[N][N], h[N], mx, flg, sa, sb;
void init() {
	mx = flg = sa = sb = 0;
}
bool cheak() {
	deque<int>q;
	for (int i = 1; i <= n; i++)q.push_back(a[i]);
	for (int i = 1; i <= n - m; i++) {
		if (h[i] == 1) {
			int add = q.front();
			q.pop_front();
			add ^= q.front();
			q.pop_front();
			q.push_back(add);
		}
		if (h[i] == 2) {
			int add = q.back();
			q.pop_back();
			add ^= q.back();
			q.pop_back();
			q.push_front(add);
		}
	}
	for (int i = 1; i <= m; i++) {
		if (q.front() != b[i])return 0;
		q.pop_front();
	}
	return 1;
}
void dfs(int x) {
	if (x > n - m)
		if (cheak()) {
			flg = 1;
			return;
		}
	h[x] = 1;
	dfs(x + 1);
	if (flg)return;
	h[x] = 2;
	dfs(x + 1);
	if (flg)return;
}
void p() {
	cout << "Yes";
	el;
	for (int i = 1; i <= n - m; i++)
		cout << h[i] << " ";
	el;
}
void solve() {
	init();
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sa ^= a[i];
	}
	for (int i = 1; i <= m; i++) {
		cin >> b[i];
		sb ^= b[i];
	}
	if (sa != sb) {
		cout << "No";
		el;
		return;
	}
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= m; j++) {
			if (a[i] == b[j])f[i][j] = f[i - 1][j - 1] + 1;
			else f[i][j] = 0;
			mx = max(mx, f[i][j]);
		}
	if (m - mx > n - m) {
		cout << "No";
		el;
		return;
	}
	if (m == 1) {
		cout << "Yes";
		el;
		for (int i = 1; i < n; i++)cout << "1 ";
		el;
		return;
	}
	if (m == 2) {
		for (int i = 1; i <= n - m; i++)h[i] = 1;
		for (int i = 1; i <= n; i++) {
			int q = a[i];
			for (int j = i + 1; j <= n; j++) {
				q ^= a[j];
				if (q == b[1]) {
					p();
					return;
				}
				if (q == b[2]) {
					p();
					return;
				}
			}
		}
		cout << "No";
		el;
		return;
	}
	if (c == 1 || c == 2) {
		dfs(1);
		if (flg)p();
		else cout << "No\n";
		return;
	}
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> T;
	while (T--)solve();
	return 0;
}
//为什么要在昨天晚上听歌
//满脑子都是 我也不想在这里
//我真的不想在这里了