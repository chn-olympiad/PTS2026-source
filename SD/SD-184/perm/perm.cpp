#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

int id, N;

void init(int c, int t) {
	id = c;
}

unordered_map<long long, int> mp;

int recall(int l, int r) {		// ׷�仯
  if (l == 0 && r == N - 1) return N;
	l ++, r ++ ;
	long long k = 1ll * (l - 1) * N + r;
	if (mp.count(k)) return mp[k];
	int res = query(l - 1, r - 1);
	mp[k] = res;
	return res;
}

vector<int> perm(int n) {
	vector<int> res(n, -1);
	mp.clear();
	N = n;

	int o0 = -1;

	if (id == 9 || id == 10) {
		o0 = 0;
	} else {
		int lo = 0, hi = n - 1;
		while (lo <= hi) {
			int mid = lo + hi >> 1;
			if (recall(0, mid)) o0 = mid, hi = mid - 1;
			else lo = mid + 1;
		}
	}
	assert(~o0);
	res[o0] = 0;

	int l = o0, r = o0, lst = 1;

	set<int> A, B;
	for (int i = 0; i < n; ++ i )
		if (i != o0) {
			A.insert(i), B.insert(-i);
		}

	if (id == 11 || id == 12) {
		int l, r;
		l = r = o0;
    for (int i = 1; i < n; ++ i ) {
      bool o;     // 0 l-1, 1 r+1
      if (l == 0) o = 1;
      else if (r == n - 1) o = 0;
      else {
          if (recall(l - 1, r) > i) o = 0;
          else o = 1;
      }
      if (o == 0) l --, res[l] = i;
      else r ++, res[r] = i;
    }
    return res;
	}

	if (id == 13 || id == 14) {
		set<int> S;
		for (int i = 0; i < n; ++ i )
			if (i != o0) S.insert(i);
		
		while (l > 0 || r < n - 1) {
			vector<int> era;
			if (l == 0 || recall(l, n - 1) > lst) {
				int lo = r + 1, hi = n - 1, o = -1, mex;
				while (lo <= hi) {
					int mid = lo + hi >> 1;
					int t = recall(l, mid);
					if (t > lst) o = mid, hi = mid - 1, mex = t;
					else lo = mid + 1;
				}

				int cnt = lst + 1;
				for (auto it = S.lower_bound(l); it != S.end() && *it < o && cnt < mex; ++ it ) {
					int i = *it;
					assert(res[i] == -1);
					era.push_back(i);
					res[i] = cnt ++ ;
				}
				era.push_back(o);
				res[o] = lst;

				r = o, lst = mex;
			} else {
				int lo = 0, hi = l - 1, o = -1, mex;
				while (lo <= hi) {
					int mid = lo + hi >> 1;
					int t = recall(mid, r);
					if (t > lst) o = mid, lo = mid + 1, mex = t;
					else hi = mid - 1;
				}

				int cnt = lst + 1;
				for (auto it = S.lower_bound(o + 1); it != S.end() && *it <= r && cnt < mex; ++ it ) {
					int i = *it;
					assert(res[i] == -1);
					res[i] = cnt ++ ;
					era.push_back(i);
				}
				res[o] = lst;
				era.push_back(o);
				l = o, lst = mex;
			}
			for (int j : era) S.erase(j);
		}

		vector<int> pos, f(n);
		int cnt = 0;
		for (int i = 0; i < n; ++ i )
			if (res[i] == -1) pos.push_back(i);
			else f[res[i]] = 1;
		for (int i = 0; i < n; ++ i )
			if (!f[i]) res[pos[cnt ++ ]] = i;

		return res;
	}


	while (l > 0 || r < n - 1) {
		while (l > 0) {
			if (lst == recall(0, r)) break;
			l -- ;
			int nxt = recall(l, r);
			if (nxt == lst) continue;

			int o = l;

			vector<int> era;
			res[o] = lst;
			era.push_back(o);

			int cnt = lst + 1;
			for (auto it = B.lower_bound(-r); it != B.end() && -*it >= o && cnt < nxt; ++ it ) {
				int i = -*it;
				assert(res[i] == -1);
				res[i] = cnt ++ ;
				era.push_back(i);
			}

			for (int i : era) {
				A.erase(i), B.erase(-i);
			}

			lst = nxt, l = o;
		}

		while (r < n - 1) {
			if (lst == recall(l, n - 1)) break;
			r ++ ;
			int nxt = recall(l, r);
			if (nxt == lst) continue;

			int o = r;

			vector<int> era;
			res[o] = lst;
			era.push_back(o);

			int cnt = lst + 1;
			for (auto it = A.lower_bound(l); it != A.end() && *it <= o && cnt < nxt; ++ it ) {
				int i = *it;
				assert(res[i] == -1);
				res[i] = cnt ++ ;
				era.push_back(i);
			}

			for (int i : era) {
				A.erase(i), B.erase(-i);
			}

			lst = nxt, r = o;
		}
	}

	vector<int> pos, f(n);
	int cnt = 0;
	for (int i = 0; i < n; ++ i )
		if (res[i] == -1) pos.push_back(i);
		else f[res[i]] = 1;
	for (int i = 0; i < n; ++ i )
		if (!f[i]) res[pos[cnt ++ ]] = i;

	return res;
}
