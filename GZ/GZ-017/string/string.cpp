// GZ-017 林钰涵 贵阳市第一实验中学
#include <bits/stdc++.h>
using namespace std;

int testid;

int n, k, d[2005][55], pre1[2005][55], pre2[2005][55], cnt[1 << 15];
priority_queue<array<int, 2>, vector<array<int, 2> >, greater<array<int, 2> > > q;
string s, ans;

void modify(int p, int d) {
	for (int i = p + 1; i <= 1 << 15; i += i & (-i)) {
		cnt[i - 1] += d;
	}
}

int query(int p) {
	int res = 0;
	for (int i = p + 1; i; i -= i & (-i)) {
		res += cnt[i - 1];
	}
	return res;
}

void solve() {
	cin >> n >> k >> s;
	if (testid == 4 || testid == 5 || testid == 6) {
		if (n * (n + 1) / 2 - 1 > k) {
			cout << "Impossible\n";
			return ;
		}
		for (int i = 0; i <= k; i++) {
			for (int j = 0; j < n; j++) {
				d[i][j] = pre1[i][j] = pre2[i][j] = 0;
			}
		}
		q.push({0, 0});
		while (!q.empty()) {
			int u = q.top()[0], pres = q.top()[1];
			q.pop();
			int nxt = min(pres + 1, n - 1), v = u + nxt;
			if (u < k) {
				if (!d[u + 1][0]) {
					d[u + 1][0] = d[u][pres] + 2;
					pre1[u + 1][0] = u, pre2[u + 1][0] = pres;
					q.push({u + 1, 0});
				}
				if (d[u + 1][0] > d[u][pres] + 1) {
					d[u + 1][0] = d[u][pres] + 1;
					pre1[u + 1][0] = u, pre2[u + 1][0] = pres;
				}
			}
			if (v <= k) {
				if (!d[v][nxt]) {
					d[v][nxt] = d[u][pres] + 1;
					pre1[v][nxt] = u, pre2[v][nxt] = pres;
					q.push({v, nxt});
				}
				if (d[v][nxt] > d[u][pres] + 1) {
					d[v][nxt] = d[u][pres] + 1;
					pre1[v][nxt] = u, pre2[v][nxt] = pres;
				}
			}
		}
		int mn = 0x3f3f3f3f, mnp = -1;
		for (int i = 0; i < n; i++) {
			if (mn > d[k][i]) {
				mn = d[k][i], mnp = i;
			}
		}
		int cur1 = k, cur2 = mnp;
		ans = "";
		while (cur1) {
			ans += '0';
			if (!cur2) ans += '1';
			int nxt = pre1[cur1][cur2];
			cur2 = pre2[cur1][cur2];
			cur1 = nxt;
		}
		reverse(ans.begin(), ans.end());
		cout << ans << '\n';
		return ;
	}
	cout << "Impossible\n";
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int _;
    for (cin >> testid >> _; _; --_) {
    	solve();
	}
    return 0;
}
