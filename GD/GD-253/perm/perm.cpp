#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include "perm.h"
#define mems(x, v) memset((x), (v), sizeof (x))
#define mcpy(x, y) memcpy((x), (y), sizeof (x))
using namespace std;
typedef pair <int, int> pii;
typedef long long ll;
typedef unsigned long long ull;
typedef long double wisdom;

void init(int c, int T) {
	//qwq
}
vector <int> perm(int n) {
	vector <int> ans(n, -1), vis(n); vector <pii> lim; int zp = -1;
	for (int i = 0, mn = 1e9, v; i < n; i++) {
		if ((v = (i == n - 1 ? 0 : query(i + 1, n - 1))) < mn) mn = v, ans[i] = v; else lim.push_back({mn, i});
		if (mn == 0) {zp = i; break;}
	}
	for (int i = n - 1, mn = 1e9, v; ~i; i--) {
		if ((v = (i == zp ? 0 : query(0, i - 1))) < mn) mn = v, ans[i] = v; else lim.push_back({mn, i});
		if (mn == 0) break;
	}
	for (int i = 0; i < n; i++) if (~ans[i]) vis[ans[i]] = true;
	vector <int> Ve; for (int i = 0; i < n; i++) if (!vis[i]) Ve.push_back(i);
	sort(lim.begin(), lim.end(), greater <pii>()); sort(Ve.begin(), Ve.end(), greater <int>());
	for (int i = 0, sz = lim.size(); i < sz; i++) ans[lim[i].second] = Ve[i];
	return ans;
}
