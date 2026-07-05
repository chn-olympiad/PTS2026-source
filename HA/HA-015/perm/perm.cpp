#include <bits/stdc++.h>
#include "perm.h"
#define fi first
#define se second
#define pii pair<int, int>
#define rep(i, a, b) for(int i = (a); i <= (b); i ++)
#define qep(i, a, b) for(int i = (a); i >= (b); i --)
using namespace std;

const int N = 30005;
int C, T;
bool vis[N];
vector <int> v;
map <pair<int, int>, int> mp;
set <int> s, s2;

void init(int c, int t) {
	C = c; T = t;
    return;
}

int ASK(int l, int r) {
	if(mp.count({l, r})) return mp[{l, r}];
	int num = query(l, r); mp[{l, r}] = num;
	return num;
}

pii find_right(int p, int L, int x, int n) {
	int l = L, r = n - 1, ans = -1, ans2 = -1;
	while(l <= r) {
		int mid = (l + r) >> 1;
		int num = ASK(p, mid);
		if(num > x) r = mid - 1, ans = mid, ans2 = num;
		else l = mid + 1;
	} 
	return {ans, ans2};
}

pii find_left(int p, int R, int x) {
	int l = 0, r = R, ans = -1, ans2 = -1;
	while(l <= r) {
		int mid = (l + r) >> 1;
		int num = ASK(mid, p);
		if(num > x) l = mid + 1, ans = mid, ans2 = num; 
		else r = mid - 1;
	} 
	return {ans, ans2};
}

void fillin(int p0, int l, int r, int x) {
	auto p = s2.lower_bound(l);
	while(p != s2.end() && *p <= r) {
		int num = (*s.begin());
		if(num > x) break;
		if(*p != p0 && !v[*p]) v[*p] = num, s.erase(s.begin());
		p = s2.erase(p);
	}
}

std::vector <int> perm(int n) {
	v.clear(); v.resize(n); mp.clear();
    if(9 <= C && C <= 10) {
    	rep(i, 0, n - 1) vis[i] = 0;
		v[0] = 0; vis[0] = 1;
    	queue <int> q;
    	int lst = 1;
    	rep(i, 1, n - 1) {
    		int num = ASK(0, i);
    		if(num > lst) {
    			v[i] = lst; 
    			vis[lst] = 1;
    			lst = num;
    		}
    	}
    	rep(i, 0, n - 1) if(!vis[i]) q.push(i);
    	rep(i, 1, n - 1) {
    		if(!v[i]) {
    			v[i] = q.front();
    			q.pop();
    		}
    	}
    	return v;
    }
   	s.clear(); rep(i, 1, n - 1) s.insert(i);
   	s2.clear(); rep(i, 0, n - 1) s2.insert(i);
	int p0 = find_right(0, 0, 0, n).fi, l = p0, r = p0, lst = 1;
	s2.erase(p0);
	while(r - l + 1 != n) {
		int num = ASK(l, n - 1);
		if(num > lst) { 
			pii p = find_right(l, r + 1, lst, n);
			v[p.fi] = lst; s.erase(lst); s2.erase(p.fi);
			fillin(p0, l, p.fi, p.se - 1);
			r = p.fi; lst = p.se;
		} 
		else { 
			pii p = find_left(r, l - 1, lst);
			v[p.fi] = lst; s.erase(lst); s2.erase(p.fi);
			fillin(p0, p.fi, r, p.se - 1);
			l = p.fi; lst = p.se;
		}
	}
	fillin(p0, 0, n - 1, n - 1);
	return v;
}
