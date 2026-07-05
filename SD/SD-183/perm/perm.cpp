#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

int C;

void init(int c, int t) {
	C = c;
    return;
}

vector<int> perm(int n) {
    if (C <= 8 || C >= 15) {
    	vector <int> ans;
    	ans.resize(n);
    	int L = 0, R = n - 1, at = 0;
    	while (L <= R) {
    		int mid = (L + R) >> 1;
    		if (query(0, mid)) {
    			at = mid;
    			R = mid - 1;
			} else {
				L = mid + 1;
			}
		}
    	ans[at] = 0;
    	stack <int> s;
    	int l = at, r = at, now = 1;
    	while (l != 0 || r != n - 1) {
    		if (query(0, r) > now) {
    			-- l;
    		    int lst = 0;
    			while ((lst = query(l, r)) == now) {
    				s.push(l);
    				-- l;
				}
				ans[l] = now;
				for (int i = now + 1; i < lst; ++ i ) {
					ans[s.top()] = i;
					s.pop();
				}
				now = lst;
			} else {
				++ r;
				int lst = 0;
				while ((lst = query(l, r)) == now) {
					s.push(r);
					++ r;
				}
				ans[r] = now;
				for (int i = now + 1; i < lst; ++ i ) {
					ans[s.top()] = i;
					s.pop();
				}
				now = lst;
			}
		}
		return ans;
	}
    if (C == 9 || C == 10) {
    	vector <int> ans;
    	ans.resize(n);
    	ans[0] = 0;
    	stack <int> s;
    	int at = 0, now = 1;
    	while (at < n - 1) {
    		++ at;
    		int lst = 0;
    		while ((lst = query(0, at)) == now) {
    			s.push(at);
    			++ at;
			}
			ans[at] = now;
		    for (int i = now + 1; i < lst; ++ i ) {
		    	ans[s.top()] = i;
		    	s.pop();
			}
			now = lst;
		}
		return ans;
	}
	if (C == 11 || C == 12) {
		vector <int> ans;
    	ans.resize(n);
    	int L = 0, R = n - 1, at = 0;
    	while (L <= R) {
    		int mid = (L + R) >> 1;
    		if (query(0, mid)) {
    			at = mid;
    			R = mid - 1;
			} else {
				L = mid + 1;
			}
		}
    	ans[at] = 0;
    	stack <int> s;
    	int l = at, r = at, now = 1;
    	int lst = -1;
    	while (l != 0 || r != n - 1) {
    		if (l == 0) {
    			for (int i = r + 1; i < n; ++ i ) ans[i] = now ++ ;
    			break;
			}
			if (r == n - 1) {
				for (int i = l - 1; i >= 0; -- i ) ans[i] = now ++ ;
				break;
			}
		    if (lst == -1) {
		    	if (query(l - 1, r) != now) {
		    		lst = 0;
				} else {
					lst = 1;
				}
				continue;
			}
			if (lst == 0) {
				while (l - 1 >= 0 && query(l - 1, r) != now) {
					ans[ -- l] = now ++ ;
				}
				if (l - 1 >= 0) {
					ans[ ++ r] = now ++ ;
				}
				lst ^= 1;
			} else {
				while (r + 1 < n  && query(l, r + 1) != now) {
					ans[ ++ r] = now ++ ;
				}
				if (r + 1 < n) {
					ans[ -- l] = now ++ ;
				}
				lst ^= 1;
			} 
		}
		return ans;
	}
	if (C == 13 || C == 14) {
		vector <int> ans;
    	ans.resize(n);
    	int L = 0, R = n - 1, at = 0;
    	while (L <= R) {
    		int mid = (L + R) >> 1;
    		if (query(0, mid)) {
    			at = mid;
    			R = mid - 1;
			} else {
				L = mid + 1;
			}
		}
    	ans[at] = 0;
    	stack <int> s;
    	int l = at, r = at, now = 1;
    	while (l != 0 || r != n - 1) {
    		if (query(0, r) != now) { 
    		    if (r - l + 1 > n - 15) {
    		    	-- l;
	    		    int lst = 0;
	    			while ((lst = query(l, r)) == now) {
	    				s.push(l);
	    				-- l;
					}
					ans[l] = now;
					for (int i = now + 1; i < lst; ++ i ) {
						ans[s.top()] = i;
						s.pop();
					}
					now = lst;
					continue;
				} 
    			int L = 0, R = l - 1, res = 0;
    			while (L <= R) {
    				int mid = (L + R) >> 1;
    				if (query(mid, r) != now) {
    					res = mid;
    					L = mid + 1;
					} else {
						R = mid - 1;
					}
				}
				int lst = query(res, r);
				ans[res] = now;
				for (int i = res + 1; i < l; ++ i ) {
					s.push(i);
				}
				for (int i = now + 1; i < lst; ++ i ) {
					ans[s.top()] = i;
					s.pop();
				}
				l = res;
				now = lst;
			} else {
				if (r - l + 1 > n - 15) {
					++ r;
					int lst = 0;
					while ((lst = query(l, r)) == now) {
						s.push(r);
						++ r;
					}
					ans[r] = now;
					for (int i = now + 1; i < lst; ++ i ) {
						ans[s.top()] = i;
						s.pop();
					}
					now = lst;
					continue;
				}
				int L = r + 1, R = n - 1, res = 0;
				while (L <= R) {
					int mid = (L + R) >> 1;
					if (query(l, mid) != now) {
						res = mid;
						R = mid - 1;
					} else {
						L = mid + 1;
					}
				}
				int lst = query(l, res);
				ans[res] = now;
				for (int i = r + 1; i < res; ++ i ) {
					s.push(i);
				}
				for (int i = now + 1; i < lst; ++ i ) {
					ans[s.top()] = i;
					s.pop();
				}
				r = res;
				now = lst;
			}
		}
		return ans;
	}
	vector <int> ans;
	ans.reserve(n); 
	for (int i = 0; i < n; ++ i ) ans[i] = i;
	return ans;
}


