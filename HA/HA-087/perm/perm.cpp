#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 3e4 + 10;
int C;
void init(int c, int t) {
	C = c;
    return;
}
namespace Sol1 {
	int a[15][15];
	int p[N], vis[N];
	std::vector<int> solve (int n) {
		for (int i = 0; i < n; ++i)
			for (int j = i; j < n; ++j)
				a[i][j] = query (i, j);
		iota (p + 1, p + n, 1);
		do {
			bool flag = 0;
			for (int i = 0; i < n; ++i) {
				int now = 0;
				for (int i = 0; i < n; ++i) vis[i] = 0;
				for (int j = i; j < n; ++j) {
					vis[p[j]] = 1;
					while (vis[now]) ++now;
					if (now != a[i][j]) {
						flag = 1;
						break;
					}
				}
				if (flag) break;
			}
			if (!flag) break;
		} while (next_permutation (p, p + n));
		vector <int> ans;
		for (int i = 0; i < n; ++i) ans.push_back (p[i]);
	    return ans;
	}
}
namespace Sol2 {
	int l, r, n;
	int find (int p) {
		
		int L = 0, R = l - 1, mid, f = 0;
		while (L < R) {
			mid = (L + R + 1) >> 1;
			if (query (mid, r) != p) L = mid, f = 1;
			else R = mid - 1;
		}
		if (f) return L;
		
		L = r + 1, R = n - 1;
		while (L < R) {
			mid = (L + R) >> 1;
			if (query (l, mid) != p) R = mid;
			else L = mid + 1;
		}
		return L;
		
//		for (int i = l - 1; ~i; --i)
//			if (query (i, r) != p) return i;
//		for (int i = r + 1; i < n; ++i)
//			if (query (l, i) != p) return i;
	}
	vector <int> solve (int n) {
		set <int> s; 
		vector <int> q (n);
		for (int i = 0; i < n; ++i) s.insert (i), q[i] = 0;
		for (int i = 0; i < n; ++i) {
			if (query (0, i) != 0) {
				q[i] = 0; l = r = i;
				s.erase (i);
				break;
			}
		}
		for (int now = 1; now < n; ++now) {
			int pos;
			if (query (l, r) > now) {
				pos = *s.lower_bound (l);
				s.erase (pos); q[pos] = now;
				continue;
			}
			bool flag = 0;
			pos = find (now); q[pos] = now; s.erase (pos);
			if (pos < l) l = pos;
			else r = pos;
		}
		return q;
	}
}
namespace Sol3 {
	bool vis[N], v[N];
	vector <int> solve (int n) {
		vector <int> q (n);
		for (int i = 1; i < n; ++i) vis[i] = 0, v[i] = 0;
		q[0] = 0; int now = 1, t = 1, j = 1;
		for (int i = 1; i < n; ++i) {
			int x = query (0, i);
			if (x > now) {
				q[i] = now; vis[now] = 1; v[i] = 1;
				while (t < x) {
					if (!vis[t]) {
						while (v[j]) ++j; v[j] = 1;
						q[j] = t; vis[t] = 1;
					}
					t++;
				}
				now = x;
			}
		}
		return q;
	}
}
std::vector<int> perm (int n) {
	if (C >= 9 && C <= 10) {
		return Sol3::solve (n);
	}
	Sol2::n = n;
	return Sol2::solve (n);
}
