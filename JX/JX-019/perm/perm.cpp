#include <bits/stdc++.h>
#include "perm.h"
#define rep(i, l, r) for (int i = l; i <= (r); ++i)
#define req(i, l, r) for (int i = l; i < (r); ++i)
#define per(i, r, l) for (int i = r; i >= (l); --i)
#define qer(i, r, l) for (int i = r; i > (l); --i)
#define eb emplace_back
#define pb push_back
using namespace std;
using ll = long long;
using pii = pair<int, int>;
const int N = 3e4 + 5, N1 = 102;
int C, m, qr[N1][N1];
bool flag = false, vis[N], f[N];
vector<int> p;
void init(int c, int t) {
	C = c;
	return;
}
void dfs1(int pos) {
	if (flag) return;
	if (pos == m) {
		flag = true;
		return;
	}
	for(int i = 0; !flag && i < m; ++i) if (!vis[i]) {
		p[pos] = i;
		bool tag = true;
		int cur = 0;
		memset(f, 0, m);
		for (int j = pos; ~j; --j) {
			f[p[j]] = true;
			while (cur < m && f[cur]) ++cur;
			if (qr[j][pos] != cur) {
				tag = false;
				break;
			}
		}
		if (tag) vis[i] = true, dfs1(pos + 1), vis[i] = false;
	}
}
int qry(int l, int r) {
	return ~qr[l][r] ? qr[l][r] : qr[l][r] = query(l, r);
}
vector<int> perm(int n) {
	m = n;
	if (n > 10) {
		p.resize(n);
		req(i, 0, n) p[i] = -1;
		req(l, 0, n) req(r, l, n) qr[l][r] = -1;
		qr[0][n - 1] = n;
		vector<int> nds[N1];
		req(i, 0, n) {
			int l = i, r = n - 1, pos = i;
			int tot = 0;
			while (pos + 1 < n) {
				l = pos + 1, r = n - 1;
				int val = qry(i, pos), temp = pos;
				// nds[l].eb(val);
				while (l <= r) {
					int mid = l + r >> 1;
					if (qry(i, mid) != val) r = mid - 1, pos = mid;
					else l = mid + 1;
				}
				if (pos != temp) p[pos] = val;// nds[l].eb(qry(i, pos)); // cerr << pos << "->" << val << endl;
				else break;
			}
		}
		memset(vis, 0, n);
		req(i, 0, n) if (~p[i]) vis[p[i]] = true;
		// req(i, 0, n) cerr << p[i] << ' ';
		// cerr << endl;
		// int cur = 0;
		// req(i, 0, n) if (p[i] == -1) {
		// 	while (cur < n && vis[cur]) ++cur;
		// 	p[i] = cur;
		// 	vis[cur++] = true;
		// }
		int cur = 0;
		req(i, 0, n) if (p[i] == -1) {
			if (i + 1 == n || vis[qry(i + 1, n - 1)]) {
				while (cur < n && vis[cur]) ++cur;
				p[i] = cur;
				vis[cur++] = true;
			}
			else p[i] = qry(i + 1, n - 1), vis[p[i]] = true;
		}
		return p;
	}
	req(l, 0, n) req(r, l, n) qr[l][r] = query(l, r);
	p.resize(n);
	flag = false, dfs1(0);
	return p;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
g++ template_grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
ulimit -s 256000000
*/