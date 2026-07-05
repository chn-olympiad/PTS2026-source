#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int MAXN = 30000;
bool vis[MAXN + 5];
void init(int c, int t) {}
std::vector<int> perm(int n) {
	vector<int> a(n, 0), b;
	vector<array<int, 3> > c;
	memset(vis, 0, sizeof(vis));
	int lst = -1;
	for (int i = 0, j = n; i < n, j > 0; i ++) {
		int res = i + 1 <= n - 1 ? query(i + 1, n - 1) : 0;
		if (res < j) {
			a[i] = j = res;
			vis[a[i]] = 1;
			if (lst + 1 <= i - 1)
				c.push_back({lst >= 0 ? a[lst] : n, lst + 1, i - 1});
			lst = i;
		}
	}
	int mid = lst;
	lst = n;
	for (int i = n - 1, j = n; i > mid; i --) {
		int res = 0 <= i - 1 ? query(0, i - 1) : 0;
		if (res < j) {
			a[i] = j = res;
			vis[a[i]] = 1;
			if (i + 1 <= lst - 1)
				c.push_back({lst < n ? a[lst] : n, i + 1, lst - 1});
			lst = i;
		}
	}
	if (mid + 1 <= lst - 1)
		c.push_back({lst < n ? a[lst] : n, mid + 1, lst - 1});
	for (int i = 0; i < n; i ++) if (! vis[i]) b.push_back(i);
	sort(c.begin(), c.end(), greater<array<int, 3> >());
	//printf("%d\n", (int) c.size());
	for (int i = 0; i < (int) c.size(); i ++) {
		//printf("%d %d\n", i, (int) b.size());
		array<int, 3> tmp = c[i];
		while (tmp[1] <= tmp[2]) {
			int j = b.back();
			//printf("%d\n", (int) b.size());
			if (vis[j]) continue;
			if (j > tmp[0]) {
				a[tmp[1] ++] = j;
				vis[j] = 1;
				b.pop_back();
			}
		}
	}
	//puts("ok");
	//exit(0);
	//for (int i = 0; i < n; i ++) printf("%d ", a[i]);
	//putchar('\n');
	return a;
}
