#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define arr array <int, 3>

const int N = 3e4 + 5;
void init(int c, int t) { return; }
int pre[N], suf[N], ans[N]; bool vis[N];
int qry(int l, int r) {
	if (l > r) return 0;
	else return query(l, r);
}
vector <int> perm(int n) {
	memset(ans, -1, sizeof ans); memset(vis, false, sizeof vis); vector <arr> v;
	int pos = 0;
	for (int i = 0, lst = 0; i < n; i++) {
		pre[i] = qry(i + 1, n - 1);
		if (pre[i] != pre[i - 1]) { if (lst + 1 <= i - 1) v.push_back({pre[lst], lst + 1, i - 1}); lst = i; }
		if (pre[i] == 0) { pos = i; break; }
	}
	for (int i = n - 1, lst = n - 1; i >= pos; i--) {
		if (i != pos) suf[i] = qry(0, i - 1); else suf[i] = 0;
		if (suf[i] != suf[i + 1]) { if (i + 1 <= lst - 1) v.push_back({suf[lst], i + 1, lst - 1}); lst = i; }
	}
	ans[pos] = 0; vis[0] = 1;
	for (int i = 0; i < pos; i++) if (!vis[pre[i]]) ans[i] = pre[i], vis[pre[i]] = true;
	for (int i = n - 1; i > pos; i--) if (!vis[suf[i]]) ans[i] = suf[i], vis[suf[i]] = true;
	vector <int> st; for (int i = 0; i < n; i++) if (!vis[i]) st.push_back(i);
	sort(v.begin(), v.end(), greater <arr>());
	for (auto [x, l, r] : v) { for (int i = l; i <= r; i++) ans[i] = st.back(), st.pop_back(); } 
	vector <int> azusa; for (int i = 0; i < n; i++) azusa.push_back(ans[i]);
	return azusa;
}

