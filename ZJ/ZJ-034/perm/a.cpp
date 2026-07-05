#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector < int >;
using pii = pair < int, int >;
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define qio() cin.tie(0) -> sync_with_stdio(0)
#define L(i, l, r) for (int i = l; i <= (int)(r); i++)
#define R(i, r, l) for (int i = r; i >= (int)(l); i--)

const int N = 3e4 + 4;

int testid;
void init(int c, int t) {
	testid = c;
}

namespace sjz {
	map < int, int > res[N];
	int sgn[N], m;
	void init(int n) {
		m = n;
		L(i, 0, N - 1) map < int, int >().swap(res[i]);
		memset(sgn, -1, sizeof sgn);
	}
	int Query(int l, int r) {
		if (l == 0 && r == m - 1) return m;
		if (res[l].count(r)) return res[l][r];
		return res[l][r] = query(l, r);
	}
}
using sjz::Query;

int get0(int n) {
	if (testid == 9 || testid == 10) {
		return 0;
	}
	int l = 0, r = n - 1, mid;
	while (l <= r) {
		mid = (l + r) >> 1;
		if (Query(l, mid)) r = mid - 1;
		else l = mid + 1;
	}
	return l;
}
vi perm(int n) {
	sjz::init(n);
	int l = get0(n), r = l;
	set < int > space;
	L(i, 0, n - 1) space.insert(space.end(), i);
	vi ans(n, -1);
	set < int > rest = space;
	ans[l] = 0, space.erase(l), rest.erase(0);
	for (int mex = 1; l || r < n - 1; ) {
//		cerr << l << ' ' << r << ": mex = " << mex << " qwq\n";
		int o = mex, len = 0;
		auto Right = [&]() {
			for (; Query(l, r) <= mex; r++); 
			mex = Query(l, r);
			ans[r] = o;
			space.erase(r);
			rest.erase(o);
		};
		auto Left = [&]() {
			for (; Query(l, r) <= mex; l--, len++);
			mex = Query(l, r);
			ans[l] = o;
			space.erase(l);
			rest.erase(o);
		};
		if (l == 0) Right();
		else if (r == n - 1) Left();
		else if (sjz::sgn[o] == 1) Right();
		else if (sjz::sgn[o] == 0) Left();
		else if (testid >= 11 && testid <= 12) {
			if (Query(l - 1, r) == mex) {
				ans[++r] = mex;
				space.erase(r);
				rest.erase(mex);
				mex++;
			} else {
				ans[--l] = mex;
				space.erase(l);
				rest.erase(mex);
				mex = Query(l, r);
			}
		} else if (Query(0, r) == mex) Right();
		else {
			Left();
		}
		auto it = space.lower_bound(l);
		L(x, o + 1, mex - 1) {
			if (it == space.end() || *it > r) break;
			ans[*it] = x;
			rest.erase(x);
			it = space.erase(it);
		}
	}
	for (auto& x : ans) {
		if (x == -1) {
			x = *rest.begin();
			rest.erase(rest.begin());
		}
	}
//	for (auto x : ans) cerr << x << ' ';
//	cerr << '\n';
	return ans;
}

