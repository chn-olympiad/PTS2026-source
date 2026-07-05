#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

int opt; 
void init(int c, int t) {
	opt = c;
    return;
}
std::vector<int> perm(int n) {
    vector<int>ans(n);
    for (int i = 0;i < n;i++) ans[i] = -1;
    int l = 0,r = n - 1,now = 0;
    if (opt == 9 || opt == 10){
    	l = r = 0;
	}else{
		while (l < r){
	    	int mid = (l + r) >> 1;
	    	int x = query(l,mid);
	    	if (x != 0) r = mid;
	    	else l = mid + 1;
		}
	}
	ans[l] = 0;
	r = l;
	now = 1;
	if (opt == 11 || opt == 12){
		while (now + 1 < n){
			int x = 0;
			x = query(l - 1,r);
			if (x != now){
				--l;
				ans[l] = now;
			}else{
				++r;
				ans[r] = now;
			}			
			++now;
		}
		for (int i = 0;i < n;i++) if (ans[i] == -1) ans[i] = n - 1;
		return ans;
	}
	map<pair<int,int> ,int> mp;
	while (now + 1 < n){
		int x = 0;
		if (l != r && r - l + 1 != now){
			if (mp.count({l,r})) x = mp[{l,r}];
			else mp[{l,r}] = x = query(l,r);
			if (x != now){
				for (int i = l+1;;i++){
					if (ans[i] == -1){               
						ans[i] = now++;
						break; 
					}
				}
				continue;
			} 
		}
		int L = 0,R = 0;
		if (l == 0 || query(0,r) == now){
			L = r + 1,R = n - 1;
			while (L < R){
				int mid = (L + R) >> 1;
				x = query(l,mid);
				if (x != now) R = mid;
				else L = mid + 1;
			}
		}else{
			L = 0,R = l - 1;
			while (L < R){
				int mid = (L + R + 1) >> 1;
				x = query(mid,r);
				if (x != now) L = mid;
				else R = mid - 1;
			}
		}
		ans[L] = now;
		l = min(l,L),r = max(r,R);
		++now;
	}
	for (int i = 0;i < n;i++) if (ans[i] == -1) ans[i] = n - 1;
    return ans;
}




