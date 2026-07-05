#include<bits/stdc++.h>
#include "perm.h"
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define irep(i, r, l) for (int i = r; i >= l; --i)
using namespace std;


const int N = 3e4 + 5;

int inc, intt, nowqry;
map <pair <int, int>, int> mp;
bool sur123[N];

void init (int c, int t) {
	inc = c, intt = t;
}

int rmidcheck (int n, int st, int l, int r) {
	int mid;
	while (l < r) {
		mid = ((l + r) >> 1);
		if (mp.count ({st, mid}) == 0) mp[{st, mid}] = query (st, mid);
		if (mp[{st, mid}] != nowqry) r = mid;
		else l = mid + 1;
	}
	if (l != n && mp.count ({st, l}) == 0) mp[{st, l}] = query (st, l);
	return l;
}

int lmidcheck (int st, int l, int r) {
	int mid;
	while (l < r) {
		mid = ((l + r) >> 1);
		if (mp.count ({mid, st}) == 0) mp[{mid, st}] = query (mid, st);
		if (mp[{mid, st}] == nowqry) r = mid;
		else l = mid + 1;
	}
	if (mp.count ({l - 1, st}) == 0) mp[{l - 1, st}] = query (l - 1, st);
	return l - 1;
}

vector <int> perm (int n) {
	vector <int> ans (n);
	set <int> lft;
	stack <int> ers;
	vector <pair <int, int> > mov;
	int lcur = 0, rcur = 0, movlen, needlen, lpot, llim, movcur, l = 0, r = n - 1, ret, mid;
	if (inc == 11 || inc == 12) {
		while (l < r) {
			mid = ((l + r) >> 1);
			if (query (0, mid) > 0) r = mid;
			else l = mid + 1;
		}
		lcur = rcur = l, ans[l] = 0;
		rep (i, 1, n - 1) {
			if (lcur == 0) ans[++rcur] = i;
			else if (rcur == n - 1) ans[--lcur] = i;
			else {
				if (query (lcur - 1, rcur) == i + 1) ans[--lcur] = i;
				else ans[++rcur] = i;
			}
		}
		return ans;
	}
	mp.clear ();
	rep (i, 0, n - 1) sur123[i] = false;
	while (l < r) {
		mid = ((l + r) >> 1);
		if (mp.count ({0, mid}) == 0) mp[{0, mid}] = query (0, mid);
		if (mp[{0, mid}] > 0) r = mid;
		else l = mid + 1;
	}
	lcur = rcur = l, nowqry = 1, ans[l] = 0, mov.push_back ({lcur, rcur}), sur123[0] = true;
	while (nowqry <= n - 1) {
		ret = rmidcheck (n, lcur, rcur + 1, n);
		if (ret != n) {
			sur123[nowqry] = true, ans[ret] = nowqry, nowqry = mp[{lcur, ret}], rcur = ret, mov.push_back ({lcur, rcur});
		}
		else {
			ret = lmidcheck (rcur, 0, lcur);
			sur123[nowqry] = true, ans[ret] = nowqry, nowqry = mp[{ret, rcur}], lcur = ret, mov.push_back ({lcur, rcur});
		}
	} 
	rep (i, 0, n - 1) if (!sur123[i]) lft.insert (i);
	movlen = mov.size (), movcur = 0;
	rep (i, 1, movlen - 1) {
		if (mov[i].first == mov[i - 1].first) lpot = mov[i - 1].second + 1, needlen = mov[i].second - 1 - mov[i - 1].second;
		else lpot = mov[i].first + 1, needlen = mov[i - 1].first - 1 - mov[i].first;
		llim = mp[{mov[movcur].first, mov[movcur].second}];
		while (needlen > 0) {
			auto stcur = lft.upper_bound (llim);
			while (needlen > 0 && *stcur < mp[{mov[movcur + 1].first, mov[movcur + 1].second}]) {
				ans[lpot + needlen - 1] = *stcur, ers.push (*stcur), stcur = next (stcur), --needlen;
			}
			llim = mp[{mov[movcur + 1].first, mov[movcur + 1].second}];
			if (needlen > 0) ++movcur;
			while (!ers.empty ()) lft.erase (ers.top ()), ers.pop (); 
		}
	}
	return ans;
}
