#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

int T = 0;

void init(int c , int t) {
	if (c == 9 || c == 10) T = 1;
	if (c == 11 || c == 12) T = 2;
	return ;
}

vector<int> perm(int n) {
    vector<int> ans(n);
    if (T == 1) {
    	int now = 1;
    	stack<int> stk;
    	for (int i = 1; i < n; i++) {
    		int x = query(0 , i);
    		if (x > now) {
    			ans[i] = now;
    			int j = now + 1;
    			while (j < x) {
    				int id = stk.top();
    				stk.pop();
    				ans[id] = j++;
				}
				now = x;
			}
		}
		return ans;
    }
    if (T == 2) {
	    int L = -1 , R = n - 1;
	    while (L < R - 1) {
	    	int mid = (L + R) >> 1;
	    	int x = query(0 , mid);
	    	if (x > 0) R = mid;
	    	else L = mid;
		}
		int l = R , r = R , now = 1;
		while (l > 0 || r < n - 1) 
			if (r >= n - 1) ans[--l] = now++;
			else if (l <= 0) ans[++r] = now++;
			else {
				int x = query(l - 1 , r);
				if (x > now) ans[--l] = now++;
				else ans[++r] = now++;
			}
		return ans;
    }
    int L = -1 , R = n - 1;
    while (L < R - 1) {
    	int mid = (L + R) >> 1;
    	int x = query(0 , mid);
    	if (x > 0) R = mid;
    	else L = mid;
	}
	int l = R , r = R , now = 1;
	stack<int> stk;
	while (l > 0 || r < n - 1) {
		if (r >= n - 1) 
			while (l > 0) {
				l--;
				int x = query(l , r);
				if (x > now) {
					ans[l] = now;
					int i = now + 1;
					while (i < x) {
						int id = stk.top();
						stk.pop();
						ans[id] = i++;
					}
					now = x;
					break;
				} else stk.push(l);
			}
		else if (l <= 0) 
			while (r < n - 1) {
				r++;
				int x = query(l , r);
				if (x > now) {
					ans[r] = now;
					int i = now + 1;
					while (i < x) {
						int id = stk.top();
						stk.pop();
						ans[id] = i++;
					}
					now = x;
					break;
				} else stk.push(r);
			}
		else {
			int x = query(0 , r);
			if (x > now)
				while (l > 0) {
					l--;
					int x = query(l , r);
					if (x > now) {
						ans[l] = now;
						int i = now + 1;
						while (i < x) {
							int id = stk.top();
							stk.pop();
							ans[id] = i++;
						}
						now = x;
						break;
					} else stk.push(l);
				}
			else
				while (r < n - 1) {
					r++;
					int x = query(l , r);
					if (x > now) {
						ans[r] = now;
						int i = now + 1;
						while (i < x) {
							int id = stk.top();
							stk.pop();
							ans[id] = i++;
						}
						now = x;
						break;
					} else stk.push(r);
				}
		}
	}
	return ans;
}

int main() {
	
}
