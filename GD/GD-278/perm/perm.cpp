#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

int C;
void init (int c, int t) {
	C = c;
}

int n, ans[110][110];
int a[20], p[20], pos[20];
bool vis[110][110];
int check() {
	for (int l = 0; l < n; l++)
		for (int r = l; r < n; r++)
			vis[l][r] = false; // mex[l][r] = n
	for (int i = 0; i < n; i++)
		pos[a[i]] = i;
	for (int i = 0; i < n; i++) {
		for (int l = 0; l < pos[i]; l++)
			for (int r = l; r < pos[i]; r++)
				if (!vis[l][r]) { // mex[l][r] = i
					vis[l][r] = true;
					if (ans[l][r] != i)
						return false;
				}
		for (int l = pos[i] + 1; l < n; l++)
			for (int r = l; r < n; r++)
				if (!vis[l][r]) {
					vis[l][r] = true;
					if (ans[l][r] != i)
						return false;
				}
	}
	for (int l = 0; l < n; l++)
		for (int r = l; r < n; r++)
			if (!vis[l][r] && ans[l][r] != n)
				return false;
	return true;
}
vector<int> perm (int N) {
	n = N;
	if (n <= 10) {
		if (n == 1) {
			vector<int> ret;
			ret.push_back (0);
			return ret;
		}
		for (int l = 0; l < n; l++)
			for (int r = l; r < n; r++)
				ans[l][r] = query (l, r);
		memset (a, -1, sizeof (a));
		int pos0 = -1, pos1 = -1;
		for (int i = 0; i < n; i++)
			if (ans[i][i] > 0)
				pos0 = i;
		for (int i = 0; i < pos0; i++)
			if (ans[i][pos0] > 1)
				pos1 = i;
		for (int i = n - 1; i > pos0; i--)
			if (ans[pos0][i] > 1)
				pos1 = i;
		if (n == 2) {
			vector<int> ret;
			ret.push_back (pos0 < pos1 ? 0 : 1);
			ret.push_back (pos1 > pos0 ? 1 : 0);
			return ret;
		}
		for (int i = 0; i < n - 2; i++)
			p[i] = i + 2;
		a[pos0] = 0;
		a[pos1] = 1;
		do {
			int pos = 0;
			for (int i = 0; i < n - 2; i++) {
				while (pos == pos0 || pos == pos1)
					pos++;
				a[pos] = p[i];
				pos++;
			}
			if (check())
				break;
		} while (next_permutation (p, p + n - 2));
		vector<int> ret;
		for (int i = 0; i < n; i++)
			ret.push_back (a[i]);
		return ret;
	} else {
		int l = 0, r = n - 1, pos0 = 0;
		while (l <= r) {
			int mid = (l + r) / 2;
			if (query (l, mid) == 0)
				l = mid + 1;
			else {
				pos0 = mid;
				r = mid - 1;
			}
		}
		l = r = pos0;
		int a[30010];
		memset (a, 0, sizeof (a));
		for (int i = 1; i < n; i++) {
			if (l > 0 && query (l - 1, r) > i)
				a[--l] = i;
			else
				a[++r] = i;
		}
		vector<int> ret;
		for (int i = 0; i < n; i++)
			ret.push_back (a[i]);
		return ret;
	}
}


