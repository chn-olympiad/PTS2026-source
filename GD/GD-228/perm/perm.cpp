#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
constexpr int N = 3e4;
int a[N + 5], b[N + 5];
int l[N + 5], r[N + 5];
bool vis[N + 5];
void init(int c, int t) {}
vector<int> perm(int n) {
	for (int i = 1; i <= n; i++) l[i] = 1;
	for (int i = 1; i <= n; i++) r[i] = n;
	memset(vis + 1, 0, n);
	vector<int> ans(n, -1);
	int pos = 1;
	for (int i = n - 1; i >= 1; i--) {
		a[i] = query(0, i - 1);
		if (!a[i]) {
			pos = i + 1;
			break;
		}
	}
	ans[pos - 1] = 0;
	a[n] = b[1] = n;
	for (int i = pos; i >= 2; i--)
		b[i] = query(i - 1, n - 1);
	int lst = pos, val = 1;
	for (int i = pos + 1; i <= n; i++)
		if (a[i] > a[i - 1]) {
			ans[i - 1] = a[i - 1], vis[a[i - 1]] = true;
			for (int j = val; j < a[i - 1]; j++) r[j] = lst - 1;
			lst = i, val = a[i - 1] + 1;
		}
	lst = pos, val = 1;
	for (int i = pos - 1; i >= 1; i--)
		if (b[i] > b[i + 1]) {
			ans[i - 1] = b[i + 1], vis[b[i + 1]] = true;
			for (int j = val; j < b[i + 1]; j++) l[j] = lst + 1;
			lst = i, val = b[i + 1] + 1;
		}
	for (int i = 1, x = pos, y = pos; i < n; i++)
		if (!vis[i]) {
			while (x && ~ans[x - 1]) x--;
			while (y < n && ~ans[y - 1]) y++;
			if (x >= l[i]) ans[x - 1] = i;
			else ans[y - 1] = i;
		}
	return ans;
}

