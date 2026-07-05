#include <bits/stdc++.h>
#include "perm.h"

typedef long long ll;
const ll MAXN = 2e5 + 5;

ll res[MAXN];
std::vector<int> ans;
ll n;
std::map<std::pair<int, int>, int> mp;

ll qry(ll l, ll r) {
	if(mp.count({l, r}))
		return mp[{l, r}];
	else
		return mp[{l, r}] = query(l, r);
}

std::vector<int> perm(int n) {
	ans.clear();
	mp.clear();
	ll nowl, nowr, now;
	for (int i = 1; i <= n; i++)
		res[i] = -1;
	
	ll L = 1, R = n;
	while(L < R) {
		ll p;
		if(R - L == 1) {
			ll p = qry(R - 1, R - 1);
			if(p == 1) {
				L = R;
				break;
			}
			break;
		}
		ll mid = (L + R) >> 1;
		if(qry(L - 1, mid - 1) > 0) {
			R = mid;
		}
		else {
			L = mid + 1;
		}
	}
	res[L] = 0;
	now = 1;
	nowl = nowr = L;
	while(now < n) {
//			std::cout << qry(0, nowr - 1) << ' ' << now << '\n';
		ll cur = qry(0, nowr - 1);
		if(cur > now) {
			ll l = 1, r = nowl;
			while(l < r) {
//				std::cout << l << ' ' << r << ' ' << cur << '\n';
				ll p;
				if(r - l == 1) {
					
					p = qry(r - 1, nowr - 1);
//					std::cout << p << ' ' << now << '\n';
					if(p > now) {
						cur = p;
						l = r;
						break;
					}
					else {
						cur = qry(l - 1, nowr - 1);
						break;
					}
				}
				ll mid = (l + r) >> 1;
				p = qry(mid - 1, nowr - 1);
				if(p > now)
					l = mid, cur = p;
				else
					r = mid - 1;
			}
//			std::cout << cur << ' ' << now << '\n';
			res[l] = now;
			ll cnt = now;
			for (int k = l; k <= nowr && cnt < cur - 1; k++) {
				if(res[k] == -1)
					res[k] = ++cnt;
			}
			now = cur;
			nowl = l;
		}
		else {
			ll l = nowr + 1, r = n;
			cur = qry(nowl - 1, n - 1);
			while(l < r) {
				ll p;
				if(r - l == 1) {
					p = qry(nowl - 1, l - 1);
					if(p > now) {
						cur = p;
						r = l;
						break;
					}
					else {
						cur = qry(nowl - 1, r - 1);
						break;
					}
				}
				ll mid = (l + r) >> 1;
				p = qry(nowl - 1, mid - 1);
				if(p > now)
					r = mid, cur = p;
				else
					l = mid + 1;
			}
			res[r] = now;
			ll cnt = now;
			for (int k = nowl; k <= r && cnt < cur - 1; k++) {
				if(res[k] == -1)
					res[k] = ++cnt;
			}
			now = cur;
			nowr = r;
		}
	}
	for (int i = 1; i <= n; i++)
		ans.emplace_back(res[i]);
	return ans;
}

void init(int c, int t) {
	return ;
}
