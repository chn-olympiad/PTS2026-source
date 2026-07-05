#include <bits/stdc++.h>
#include "perm.h"
#define F(i,a,b) for(int i=a; i<=b; ++i)
#define pb push_back
const int N = 3e4+10;
int testid;
void init(int c,int t){
	testid = c;
}
int search0(int n){
	int l = 0, r = n-1;
	while (l <= r){
		int mid = (l+r)>>1;
		if (query(0,mid) != 0) r = mid-1;
		else l = mid+1;
	}
	return l;
}
std::vector<int> solveA(int n){
	std::vector<int> res(n,0),ans(n,0);
	F(i,1,n-1) res[i] = query(0,i);
	int nowm = 0, lst = 1;
	F(i,1,n-1){
		if (res[i] > nowm+1){
			ans[i] = nowm+1;
			int num = nowm+2;
			while (lst<=n-1 && num<res[i]){
				if (!ans[lst]) ans[lst] = num++;
				++lst;
			}
			nowm = res[i]-1;
		}
	}
	return ans;
}
std::vector<int> solveB(int n){
	std::vector<int> ans(n,0);
	int pos = search0(n), l = pos, r = pos, nowm = 0;
	while (l>0 || r<n-1){
		if (r==n-1 || query(l-1,r) > nowm+1){
			ans[--l] = ++nowm;
		} else {
			ans[++r] = ++nowm;
		}
	}
	return ans;
}
std::vector<int> solveall0(int n){
	std::vector<int> ans(n,0);
	std::vector<int> fg(n,0);
	int pos = search0(n), l = pos, r = pos, nowm = 0, op1 = pos<n/2;
	std::set<int> tmp;
	while (l>0 || r<n-1){
		int chk = -1;
		if (op1){
			if (!fg[l]) fg[l] = query(l,n-1);
			chk = fg[l]; 
		} else {
			if (!fg[r]) fg[r] = query(0,r);
			chk = fg[r];
		}
		
		int op2 = chk > nowm+1;
		if ((op1^op2) == 0){
			while (r < n-1){
				++r;
				int x = query(l,r);
				if (x > nowm+1){
					ans[r] = nowm+1;
					int num = nowm+2;
					std::vector<int> era;
					for (auto id:tmp){
						if (num > x-1) break;
						ans[id] = num++;
						era.pb(id);
					}
					for (auto id:era) tmp.erase(id);
					nowm = x-1;
					break;
				} else tmp.insert(r);
			}
		} else {
			while (l > 0){
				--l;
				int x = query(l,r);
				if (x > nowm+1){
					ans[l] = nowm+1;
					int num = nowm+2;
					std::vector<int> era;
					for (auto id:tmp){
						if (num > x-1) break;
						ans[id] = num++;
						era.pb(id);
					}
					for (auto id:era) tmp.erase(id);
					nowm = x-1;
					break;
				} else tmp.insert(l);
			}
		}
	}
	return ans;
}
std::vector<int> perm(int n){
	if (testid == 9 || testid == 10){
		return solveA(n);
	} else if (testid == 11 || testid == 12){
		return solveB(n);
	} else {
		return solveall0(n);
	}
}
