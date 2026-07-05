#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 3e4+5;
int cc;
void init(int c, int t) {
	cc = c;
    return;
}
mt19937 rng(1452036);
map<int, int> mex[N];
int ask(int l, int r) {
	if(mex[l][r]) return mex[l][r];
	return mex[l][r] = query(l, r);
	return query(l, r);
}
vector<int> perm(int n) {
    vector<int> ans(n);
    stack<int> free;
    for(int i = 0; i < n; i++) mex[i].clear();
    
    int l = 0, r = n-1, mid, res, pos = 0, qq;
    while(l <= r) {
    	mid = l+r>>1;
    	if(ask(0, mid) > 0) 
			r = mid-1, pos = mid;
    	else l = mid+1;
	}
	
	int x = pos, y = pos, k = 1;
	while(x > 0 || y < n-1) {
		int o;
		if(x == 0) o = 1;
		else if(y == n-1) o = 0;
		else o = rng()&1;
		if(o) {
			l = 0, r = x-1, res = -1;
			while(l <= r) {
				mid = l+r>>1;
				if((qq=ask(mid, y)) > k) 
					l = mid+1, pos = mid, res = qq;
				else r = mid-1;
			}
			if(res > k) {
				ans[pos] = k;
				for(int i = pos+1; i < x; i++)
					free.emplace(i);
				for(int i = k+1; i < res; i++)
					ans[free.top()] = i, free.pop();
				k = res, x = pos;
				continue;
			}
			
			l = y+1, r = n-1, res = -1;
			while(l <= r) {
				mid = l+r>>1;
				if((qq=ask(x, mid)) > k)
					r = mid-1, pos = mid, res = qq;
				else l = mid+1; 
			}
			if(res > k) {
				ans[pos] = k;
				for(int i = y+1; i < pos; i++)
					free.emplace(i);
				for(int i = k+1; i < res; i++)
					ans[free.top()] = i, free.pop();
				k = res, y = pos;
			}
		}else {
			l = y+1, r = n-1, res = -1;
			while(l <= r) {
				mid = l+r>>1;
				if((qq=ask(x, mid)) > k)
					r = mid-1, pos = mid, res = qq;
				else l = mid+1; 
			}
			if(res > k) {
				ans[pos] = k;
				for(int i = y+1; i < pos; i++)
					free.emplace(i);
				for(int i = k+1; i < res; i++)
					ans[free.top()] = i, free.pop();
				k = res, y = pos;
				continue;
			}
			
			l = 0, r = x-1, res = -1;
			while(l <= r) {
				mid = l+r>>1;
				if((qq=ask(mid, y)) > k) 
					l = mid+1, pos = mid, res = qq;
				else r = mid-1;
			}
			if(res > k) {
				ans[pos] = k;
				for(int i = pos+1; i < x; i++)
					free.emplace(i);
				for(int i = k+1; i < res; i++)
					ans[free.top()] = i, free.pop();
				k = res, x = pos;
			}
		}
	}
//	cerr << "ans \n";
//	for(int i : ans) cerr << i << ' ';
//	cerr << '\n';
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

0 1
6
4 2 3 5 0 1
*/
