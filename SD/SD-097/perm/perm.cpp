#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
const int N = 30005;
int suf[N], pre[N], a[N];
int W[N];
void init(int c, int t) { return; }
//int query(int l, int r) {
//	cout << l << ' ' << r << '\n';
//	int x;
//	cin >> x;
//	return x;
//}
int qry(int l, int r) { return query(l - 1, r - 1); }
std::vector<int> perm(int n) {
	memset(suf, -1, sizeof(suf));
	memset(pre, -1, sizeof(pre));
	memset(a, -1, sizeof(a));
	memset(W, -1, sizeof(W));
	int w = 0;
	For(i, 2, n) {
		suf[i] = qry(i, n);
		if (suf[i] == 0) {
			w = i - 1;
			break;
		}
	}
	a[1] = suf[2];
	a[w] = 0;
	For(i, 2, w - 1) if (suf[i] != suf[i + 1]) a[i] = suf[i + 1];
	if (w == 1) pre[w] = 1;
	else pre[w] = qry(1, w);
	For(i, w + 1, n - 1) pre[i] = qry(1, i);
	For(i, w + 1, n - 1) if (pre[i] != pre[i - 1]) a[i] = pre[i - 1];
	a[n] = pre[n - 1];
	For(i, 1, n) if (a[i] != -1) W[a[i]] = i;
	int l = w, r = w;
	queue<int> q;
	For(i, 1, n - 1) {
		if (W[i] == -1) continue;
		while (l > W[i]) {
			l--;
			if (l != W[i]) q.push(l);
		}
		while (r < W[i]) {
			r++;
			if (r != W[i]) q.push(r);
		}
	}
//	For(i, 1, n) cout << a[i] << ' ';
//	cout << '\n'; 
//	For(i, 0, n - 1) cout << W[i] << ' ';
//	cout << '\n';
//	cout << q.size() << '\n';
	For(i, 1, n - 1) {
		if (W[i] == -1) {
			a[q.front()] = i;
			q.pop();
		}
	}
//	For(i, 1, n) cout << a[i] << ' ';
//	cout << '\n';
	vector<int> ans;
	For(i, 1, n) ans.push_back(a[i]);
	return ans;
}
//int main() {
//	//assert(freopen(".in", "r", stdin));
//	//assert(freopen(".out", "w", stdout));
//	//cin.tie(nullptr)->sync_with_stdio(false);
//	int c, t;
//	cin >> c >> t;
//	init(c, t);
//	while (t--) {
//		int n;
//		cin >> n;
//		vector<int> ans = perm(n);
//		for (auto i : ans) cout << i << ' ';
//		cout << '\n';
//	}
//	return 0;
//}
