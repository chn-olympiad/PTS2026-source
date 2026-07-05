#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int nl, nr, f;
map <int, int> mp;
// int query(int l, int r) {
//     cout << l << ' ' << r << endl;
//     int rt;
//     cin >> rt;
//     return rt;
// }
const int N = 3e4 + 10;
int find0(int l, int r) {
	if(l == r) return l;
	int mid = l + r >> 1;
	int res = query(l, mid);
	if(!res) return find0(mid + 1, r);
	return find0(l, mid);
}
vector <int> perm(int n) {
	vector <int> ans;
	ans.resize(n);
	int pos = find0(0, n - 1), val, vpo;
	ans[pos] = 0;
	mp[0] = 1;
	int lval, rval;
	ans[0] = query(1, n - 1), ans[n - 1] = query(0, n - 2);
	mp[ans[0]] = mp[ans[n - 1]] = 1;
	if(pos == 1) rval = ans[0];
	if(pos == n - 2) lval = ans[n - 1];
	int lpos = 2, dpo = 0;
	while (lpos <= pos) {
		int now = query(lpos, n - 1);
		if(lpos == pos) rval = now;
		if(now != ans[dpo]) ans[lpos - 1] = now, dpo ++, mp[now ] = 1;
		lpos ++;
	}
	int rpos = n - 3;
	dpo = n - 1;
	while (rpos >= pos) {
		int now = query(0, rpos);
		if(rpos == pos) lval = now;
		if(now != ans[dpo]) ans[rpos + 1] = now, dpo --, mp[now] = 1;
		rpos --;
	}
	int lno, rno;
	lno = lval, rno = rval;
	while (lno > 0 && mp[lno]) lno --;
	while (rno > 0 && mp[rno]) rno --;
	for (int i = 0; i < pos; i ++) {
		if(!lno) break ;
		if(ans[i] == 0) {
			ans[i] = lno;
			mp[lno] = 1;
			while (lno > 0 && mp[lno]) lno --;
		}
	}
	for (int i = n - 1; i > pos; i --) {
		if(!rno) break ;
		if(ans[i] == 0) {
			ans[i] = rno;
			mp[rno] = 1;
			while (rno > 0 && mp[rno]) rno --;
		}
	}
	lno = rno = n - 1;
	while (lno > lval && mp[lno]) lno --;
	while (rno > rval && mp[rno]) rno --;
	for (int i = 0; i < pos; i ++) {
		if(lno <= lval) break ;
		if(ans[i] == 0) {
			ans[i] = lno;
			mp[lno] = 1;
			while (lno > lval && mp[lno]) lno --;
		}
	}
	for (int i = n - 1; i > pos; i --) {
		if(rno <= rval) break ;
		if(ans[i] == 0) {
			ans[i] = rno;
			mp[rno] = 1;
			while (rno > rval && mp[rno]) rno --;
		}
	}
	return ans;
}
void init(int c, int t) {
	int n;
	while (t --) {
		cin >> n;
		f = n;
		mp.clear();
		// mp[mt(0, n - 1)] = n;
		vector <int> res = perm(n);
		for (auto u : res) cout << u << ' ';
		cout << endl;
	}
}
// signed main(void) {
//     int c, t;
//     cin >> c >> t;
// 	init(c, t);
// }
