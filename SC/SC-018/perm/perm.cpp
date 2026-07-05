#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int flag;
const int N = 3e4 + 10;
void init(int c, int t) {
	flag = c;
    return;
}
map<pair<int, int>, int>mp;
set<int>semp;
int get_res(int l, int r) {
	if(mp[{l, r}])return mp[{l, r}];
	return mp[{l, r}] = query(l, r);
}
std::vector<int> perm(int n) {
	mp.clear(), semp.clear();
	vector<int>ans;
	for(int i = 0; i < n; i++)ans.push_back(-1), semp.insert(i);
	int L = 0, R = n - 1, l = 0, r = 0;
	while(L <= R) {
		int mid = (L + R) >> 1;
		if(get_res(0, mid)) {
			l = r = mid;
			R = mid - 1;
		} else L = mid + 1;
	}
	ans[l] = 0, semp.erase(l);
	int now = 1;
	if(flag == 13 || flag == 14) {
		while(now < n) {
			if(get_res(0, r) > now) {
				L = 0, R = l - 1;
				while(L <= R) {
					int mid = (L + R) >> 1;
					if(get_res(mid, r) > now) {
						l = mid;
						L = mid + 1;
					} else R = mid - 1;
				}
				ans[l] = now;
				semp.erase(l);
			} else {
				L = r + 1, R = n - 1;
				while(L <= R) {
					int mid = (L + R) >> 1;
					if(get_res(l, mid) > now) {
						r = mid;
						R = mid - 1;
					} else L = mid + 1;
				}
				ans[r] = now;
				semp.erase(r);
			}
			for(int i = now + 1; i < get_res(l, r); i++) {
				int gi = (*semp.lower_bound(l));
				ans[gi] = i, semp.erase(gi);
			}
			now = get_res(l, r);
		}
	} else if(flag == 11 || flag == 12) {
		while(now < n - 1) {
			if(get_res(0, r) > now)ans[--l] = now;
			else ans[++r] = now;
			now++;
		}
		if(l)ans[0] = n - 1;
		else ans[n - 1] = n - 1;
	} else {
		while(now < n) {
			if(get_res(0, r) > now) {
				while(get_res(l, r) <= now)l--;
				ans[l] = now;
				semp.erase(l);
			} else {
				while(get_res(l, r) <= now)r++;
				ans[r] = now;
				semp.erase(r);
			}
			for(int i = now + 1; i < get_res(l, r); i++) {
				int gi = (*semp.lower_bound(l));
				ans[gi] = i, semp.erase(gi);
			}
			now = get_res(l, r);
		}
	}
    return ans;
}
// g++ grader.cpp nperm.cpp -o perm -std=gnu++14 -O2 -static