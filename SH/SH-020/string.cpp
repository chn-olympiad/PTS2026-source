#include <bits/stdc++.h>
using namespace std;

inline int read() {
	int res = 0;
	char ch = getchar();
	while (ch < '0' || ch > '9') ch = getchar();
	while (ch >= '0' && ch <= '9') res = (res << 3) + (res << 1) + (ch ^ 48), ch = getchar();
	return res;
}

#define endl '\n'
#define ui unsigned int

int C, T;
struct Node {
	int p, s, d;
	bool v;
	bool operator <(const Node &oth) const {
		if (p != oth.p) return p < oth.p;
		if (s != oth.s) return s < oth.s;
		if (d != oth.d) return d < oth.d;
		return v < oth.v;
	}
	bool operator ==(const Node &oth) const {
		return p == oth.p && s == oth.s && d == oth.d && v == oth.v;
	}
	inline ui hsh() {
		return (10 <= C && C <= 12) || (C >= 16)? (p << 19) | (s << 8) | (d << 5) | v : (p << 19) | (s << 8) | (d << 1) | v;
	}
};
const int N = 205;
int n, K, c[N], kmp[N], sum[N], to[N][2], a[N][2];
char ch;

inline void solve() {
	n = read(), K = read();
	for (int i = 1; i <= n; ++i) cin >> ch, c[i] = ch ^ 48;
	c[n + 1] = -1;
	for (int i = 2, j = 0; i <= n; ++i) {
		while (j && c[j + 1] != c[i]) j = kmp[j];
		if (c[j + 1] == c[i]) ++j;
		kmp[i] = j;
	}
	for (int i = 1; i <= n; ++i)
		sum[i] = sum[kmp[i]] + 1;
	--sum[n];
	for (int i = 0; i <= n; ++i)
		for (int k = 0; k < 2; ++k) {
			int j = i, cnt = 0;
			while (j && c[j + 1] != k) j = kmp[j];
			if (c[j + 1] == k) ++j;
			to[i][k] = j;
			j = i;
			while (j) cnt += c[j + 1] > k, j = kmp[j];
			cnt += c[1] > k;
			a[i][k] = cnt;
		}
	queue<Node> q;
	set<ui> d;
	map<ui, pair<Node, int>> frm;
	auto push = [&](Node &s, Node &t, int k) -> void {
		ui hsh = t.hsh();
		if (!d.count(hsh)) frm[hsh] = {s, k}, d.insert(hsh), q.push(t);
	};
	auto step = [&](Node &u, int k) -> Node {
		Node v = u;
		v.d += a[u.p][k];
		v.s += v.d;
		v.p = to[u.p][k];
		v.s += sum[v.p];
		v.v |= v.p == n;
		return v;
	};
	Node g = {0, 0, 0, 0};
	push(g, g, 0);
	while (q.size()) {
		Node u = q.front();
		// cout << u.p << " " << u.s << " " << u.d << endl;
		if (u.s == K && u.v) {
			g = u;
			break;
		}
		q.pop();
		for (int k = 0; k < 2; ++k) {
			Node v = step(u, k);
			if (v.s <= K) push(u, v, k);
		}
	}
	if (g.s != K) {
		cout << "Impossible" << endl;
		return;
	}
	vector<int> ans;
	while (!(g == Node{0, 0, 0})) {
		ui hsh = g.hsh();
		ans.push_back(frm[hsh].second);
		g = frm[hsh].first;
	}
	reverse(ans.begin(), ans.end());
	for (int c : ans) cout << c;
	cout << endl;
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	C = read(), T = read();
	while (T--) solve();
	return 0;
}