#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 3e4 + 5;
int C;
int x, t[N];
int nxt[N], vis[N];

void init(int c, int t) {
	C = c;
	return ;
}

void qry(int l, int r) {
	if(l == r) {
		x = l;
		return ;
	}
	int mid = (l + r) >> 1;
	if(query(l, mid))qry(l, mid);
	else qry(mid + 1, r);
}

int find(int x) {
	return vis[x] ? nxt[x] = find(nxt[x]) : x;
}

std::vector<int> perm(int n) {
	if(C < 9 || C > 10)qry(0, n - 1);
	else x = 0;
	if(x == 0) {
		vector<int> ans(n, 0), vis(n, 0);
		vis[0] = 1;
		for (int i = 1; i < n; i++)t[i] = query(0, i);
		for (int i = 1; i < n; i++) {
			if(t[i] != t[i - 1]) {
				ans[i] = t[i - 1];
				vis[ans[i]] = 1;
			}
		}
		for (int i = 1, j = 1; i < n; i++) {
			while(vis[j] && j < n) ++ j;
			if(!ans[i]) {
				ans[i] = j;
				++j;
			}
		}
		return ans;
	}
	if(C == 11 || C == 12) {
		vector<int> ans(n, 0);
		int l, r;
		l = r = x;
		for (int i = 1; i < n; i++) {
			if(l == 0) {
				ans[++r] = i;
				continue;
			}
			if(r == n - 1) {
				ans[--l] = i;
				continue;
			}
			if(query(l, r + 1) == i + 1) {
				ans[++r] = i;
			}else{
				ans[--l] = i;
			}
		}
		return ans;
	}
	vector<int> ans(n, 0);
	deque<int> s;
	for (int i = 0; i <= n; i++)nxt[i] = i + 1, vis[i] = 0;
	int l, r, cnt;
	l = r = x;
	cnt = 1;
	vis[x] = 1;
	for (int i = 1, j = 0, ls = 0; i < n; ) {
		int tp = 0;
		if(l == 0) {
			tp = 2;
		}else if(r == n - 1) {
			tp = 1;
		}else{
			if(query(0, r) > i) {
				tp = 1;
			} else {
				tp = 2;
			}
		}
		if(tp == 1) {
			int lef = 0, rig = l - 1;
			while(lef < rig) {
				int md = (lef + rig + 1) >> 1;
				if(query(md, r) > i) {
					lef = md;
				}else{
					rig = md - 1;
				}
			}
			j = query(lef, r);
			l = lef;
			ls += j - i;
			if(r - l + 1 - cnt == ls) {
				vis[lef] = 1;
				ans[lef] = i;
				++ cnt;
				ls --;
				for (int k = i + 1; k < j; k++)s.push_back(k);
				for (int k = find(l); k <= r; k = find(k)) {
					int h = s.front();
					s.pop_front();
					vis[k] = 1;
					ans[k] = h;
					++ cnt;
				}
				ls = 0;
			}else{
				for (int k = i + 1; k < j; k++)s.push_back(k);
				vis[lef] = 1;
				ans[lef] = i;
				++ cnt;
				ls --;
			}
		}else{
			int lef = r + 1, rig = n - 1;
			j = query(l, rig);
			while(lef < rig) {
				int md = (lef + rig) >> 1;
				if(query(l, md) > i) {
					rig = md;
				}else{
					lef = md + 1;
				}
			}
			j = query(l, rig);
			r = rig;
			ls += j - i;
			if(r - l + 1 - cnt == ls) {
				vis[rig] = 1;
				ans[rig] = i;
				++ cnt;
				ls --;
				for (int k = i + 1; k < j; k++)s.push_back(k);
				for (int k = find(l); k <= r; k = find(k)) {
					int h = s.front();
					s.pop_front();
					vis[k] = 1;
					ans[k] = h;
					++ cnt;
				}
				ls = 0;
			}else{
				for (int k = i + 1; k < j; k++)s.push_back(k);
				vis[rig] = 1;
				ans[rig] = i;
				++ cnt;
				ls --;
			}
		}
		i = j;
	}
	return ans;
}