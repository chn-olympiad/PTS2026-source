#include <bits/stdc++.h>
using namespace std;
constexpr int N = 2000;
constexpr int inf = 0x3f3f3f3f;
constexpr int calc(int l, int r) {
	return (l + r) * (r - l + 1) >> 1;
}
int c, T;
int n, k, m;
string s, ans;
bool flag = false;
int a[N + 5], b[N + 5];
int f[N + 5][2], g[N + 5][205][2][2];
struct node1 {
	int val, lst;
} path1[N + 5][2];
struct node2 {
	int op, val, lst;
} path2[N + 5][205][2][2];
inline bool check(string t) {
	int n = t.size(), cnt = 0;
	bool ok = false;
	for (int i = 0; i < n; i++)
		for (int j = i; j < n; j++) {
			string tmp = ans.substr(i, j - i + 1);
			cnt += tmp < s;
			ok |= tmp == s;
		}
	return cnt == k && ok;
}
void dfs(int now, int len) {
	if (flag) return;
	if (now > len) {
		if (check(ans)) {
			cout << ans << '\n';
			flag = true;
		}
		return;
	}
	ans += '0';
	dfs(now + 1, len);
	ans.pop_back();
	ans += '1';
	dfs(now + 1, len);
	ans.pop_back();
}
void solve() {
	ans.clear();
	flag = false;
	cin >> n >> k >> s;
	if (c <= 3) {
		for (int i = n; i <= 15; i++) {
			dfs(1, i);
			if (flag) return;
		}
		cout << "Impossible\n";
	} else if (c <= 6) {
		for (int i = 1; ; i++) {
			a[i] = calc(max(1, i - n + 2), i);
			if (a[i] > k) {
				m = i - 1;
				break;
			}
		}
		memset(f, 0x3f, sizeof(f));
		f[0][0] = 0;
		for (int i = 1; i <= m; i++)
			for (int j = a[i]; j <= k; j++) {
				int tmp = f[j - a[i]][0] + i + 1;
				if (f[j][i >= n] > tmp)
					f[j][i >= n] = tmp, path1[j][i >= n] = {i, 0};
				tmp = f[j - a[i]][1] + i + 1;
				if (f[j][1] > tmp)
					f[j][1] = tmp, path1[j][1] = {i, 0};
			}
		if (f[k][1] == inf) {
			cout << "Impossible\n";
			return;
		}
		for (int i = k, j = 1; i; ) {
			for (int _ = 1; _ <= path1[i][j].val; _++) ans += '0';
			ans += '1';
			int tmp = path1[i][j].lst;
			i -= a[path1[i][j].val], j = tmp;
		}
		ans.pop_back();
		cout << ans << '\n';
	} else if (c <= 9) {
		for (int i = 1; i <= 200; i++)
			a[i] = calc(1, i), b[i] = calc(max(1, i - n + 2), i);
		memset(g, 0x3f, sizeof(g));
		g[0][0][0][0] = g[0][0][1][0] = 0;
		for (int i = 0; i <= k; i++)
			for (int j = 0; j <= 200; j++)
				for (int l = 1; l <= 200; l++) {
					if (j >= l && i >= a[l] + (j - l) * l) {
						int tmp = g[i - a[l] - (j - l) * l][j - l][1][0] + l;
						if (g[i][j][0][0] > tmp)
							g[i][j][0][0] = tmp, path2[i][j][0][0] = {0, l, 0};
						tmp = g[i - a[l] - (j - l) * l][j - l][1][1] + l;
						if (g[i][j][0][1] > tmp)
							g[i][j][0][1] = tmp, path2[i][j][0][1] = {0, l, 1};
					}
					int lst = j - min(n - 1, l);
					if (lst >= 0 && i >= b[l] + lst * l) {
						int x = l >= n, tmp = g[i - b[l] - lst * l][lst][0][0] + l;
						if (g[i][j][1][x] > tmp)
							g[i][j][1][x] = tmp, path2[i][j][1][x] = {1, l, 0};
						tmp = g[i - b[l] - lst * l][lst][0][1] + l;
						if (g[i][j][1][1] > tmp)
							g[i][j][1][1] = tmp, path2[i][j][1][1] = {1, l, 1};	
					}
				}
		int sti = 0, stj = 0;
		for (int i = 0; i <= 200; i++)
			for (int j = 0; j <= 1; j++)
				if (g[k][sti][stj][1] > g[k][i][j][1])
					sti = i, stj = j;
		if (g[k][sti][stj][1] == inf) {
			cout << "Impossible\n";
			return;
		}
		for (int i = k, j = sti, l = stj, x = 1; i || j; ) {
			int op = path2[i][j][l][x].op, val = path2[i][j][l][x].val, lst = path2[i][j][l][x].lst;
			char ch = op + '0';
			for (int _ = 1; _ <= val; _++) ans += ch;
			int lstj = op ? j - min(n - 1, val) : j - val, lsti = i - (op ? b[val] : a[val]) - lstj * val, lstx = lst;
			i = lsti, j = lstj, l ^= 1, x = lstx;
		}
		reverse(ans.begin(), ans.end());
		cout << ans << '\n';
		assert(check(ans));
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	cin >> c >> T;
	while (T--) solve();
	return 0;
}

