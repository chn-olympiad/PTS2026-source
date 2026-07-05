#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
constexpr int N = 30005;
void init(int c, int T) {
	
}
vector<int> perm(int n) {
	vector<int> pre(n, -1), suf(n, -1), vis(n, -1);
	int pos = 0;
	pre[0] = suf[n - 1] = n;
	while (pos < n - 1) {
		int x = query(pos + 1, n - 1);
		if (!x)
			break;
		pre[++pos] = x;
	}
	vector<int> res(n, -1);
	vis[res[pos] = 0] = pos;
	for (int i = pos; i < n - 1; i++)
		suf[i] = query(0, i);
	for (int i = pos - 1; ~i; i--)
		if (pre[i] > pre[i + 1])
			vis[res[i] = pre[i + 1]] = i;
	for (int i = pos + 1; i < n; i++)
		if (suf[i] > suf[i - 1])
			vis[res[i] = suf[i - 1]] = i;
	int now = 0;
	for (int i = 1; i < n; i++)
		if (~vis[i]) {
			if (vis[i] > pos) {
				for (int j = vis[i] - 1; !~res[j]; j--) {
					while (~vis[now])
						++now;
					res[j] = now++;
				}
			} else {
				for (int j = vis[i] + 1; !~res[j]; j++) {
					while (~vis[now])
						++now;
					res[j] = now++;
				}
			}
		}
	/*
	for (int i = 0; i < n; i++)
		cerr << res[i] << ' ';
	cerr << '\n';
	*/
	return res;
}
