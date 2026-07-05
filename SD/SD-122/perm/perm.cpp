/*
I love Chtholly forever.
If happiness has a color, it must be the blue dyed by the last red.
*/

#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

namespace s2Si3nE3 {
	#define fi first
	#define se second
	#define pb push_back
	#define ppcnt __builtin_popcountll
	#define lob lower_bound
	#define upb upper_bound
	#define all(x) (x).begin(), (x).end()
	#define lwobit(x) ((x) & -(x))
	#define rep(i, l, r) for(int i = (l); i <= (r); ++ i)
	#define per(i, r, l) for(int i = (r); i >= (l); -- i)
	#define fo(i, n) rep(i, 1, n)
	#define vec vector
	#define pq priority_queue
	using ll = long long;
	using pll = pair<ll, ll>;
	using pii = pair<int, int>;
	using str = string;
	using db = double;
	template <typename T> void ckmin(T& x, T y) { if(y < x) x = y; }
	template <typename T> void ckmax(T& x, T y) { if(y > x) x = y; }
}
using namespace s2Si3nE3;

const int INF = 0x3f3f3f3f;

struct qwq {
	int l, r, w;
};

bool flag = 0, flag1 = 0, flag2 = 0;

void init(int c, int t) {
	if(1 <= c && c <= 3) {
		flag2 = 1;
	}
	if(c == 9 || c == 10) {
		flag = 1;
	}
	if(c == 11 || c == 12) {
		flag1 = 1;
	}
}

vec<int> perm(int n) {
	if(flag1) {
		vec<int> ans(n, -1);
		int l = 0, r = n - 1, c = n;
		while(l < r) {
			c --;
			if(query(l + 1, r) == c) {
				ans[l] = c;
				l ++;
			} else {
				ans[r] = c;
				r --;
			}
		}
		ans[l] = 0;
		return ans;
	}
	if(flag || flag2) {
		vec<qwq> a;
		if(flag) {
			fo(j, n) {
				a.pb({0, j - 1, query(0, j - 1)});
			}
		} else {
			fo(i, n) {
				rep(j, i, n) {
					a.pb({i - 1, j - 1, query(i - 1, j - 1)});
				}
			}		
		}
		vec<pii> b(n + 1, {-INF, INF});
		for(auto d : a) {
			b[d.w] = {max(b[d.w].fi, d.l), min(b[d.w].se, d.r)};
		}
		per(i, n - 1, 0) {
			b[i] = {max(b[i].fi, b[i + 1].fi), min(b[i].se, b[i + 1].se)};	
		}
		vec<int> ans(n, -1);
		if(flag) {
			int pos = 0;
			fo(i, n) {
				if(i == 1) {
					ans[b[i].se] = 0;
					continue;
				}
				if(b[i] != b[i - 1]) {
					ans[b[i].se] = i - 1;
				} else {
					while(pos < n && ~ans[pos]) {
						++ pos;
					}
					ans[pos] = i - 1;
				}
			}		
		} else {
			fo(i, n) {
				if(i == 1) {
					ans[b[i].fi] = 0;
					continue;			
				}
				if(b[i] == b[i - 1]) {
					rep(j, b[i].fi, b[i].se) {
						if(~ans[j]) continue;
						ans[j] = i - 1;
						break;
					}				
				} else {
					if(b[i].fi < b[i - 1].fi) {
						ans[b[i].fi] = i - 1;
					} else {
						ans[b[i].se] = i - 1;
					}
				}
			}		
		}
	    return ans;
	}
	vec<int> ans(n, -1), vis(n, 0);
	int l = 0, r = n - 1;
	while(l <= r) {
		if(l == r) {
			if(!vis[0]) vis[0] = l, ans[l] = 0;
			break;
		}
		int c = query(l, r), x = query(l + 1, r), y = query(l, r - 1);
		if(c != x) {
			ans[l] = x;
			vis[x] = l;
		}
		if(c != y) {
			ans[r] = y;
			vis[y] = r;
		}
		l ++; r --;
	}
	int pos = n - 1;
	rep(i, 0, n - 1) {
		if(~ans[i])	continue;
		while(vis[pos]) pos++;
		ans[i] = pos;
	}
	return ans;
}

