#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn = 1e5 + 100;
int pos[maxn] , tong[maxn] , n , stk[maxn] , top;
inline void init(int c , int t) {
	return ;
}
inline int erfen(int ansl , int ansr , int val) {
	if(query(ansl , n) > val) {
		int l = ansr , r = n , res = 0;
		while(l <= r) {
			int mid = (l + r) >> 1;
			if(query(ansl , mid) > val) r = mid - 1 , res = mid; 
			else l = mid + 1;
		}
		return res;
	}else {
		int l = 1 , r = ansl , res = 0;
		while(l <= r) {
			int mid = (l + r) >> 1;
			if(query(mid , ansr) > val) l = mid + 1 , res = mid;
			else r = mid - 1;
		}
		return res;
	}
}
inline vector<int> perm(int N) {
	memset(pos , -1 , sizeof pos);
	memset(tong , 0 , sizeof tong); 
	top = 0;
	n = N;
	int ansl = 0 , ansr = 0;
	int wei = erfen(1 , 1 , 0);
	ansl = ansr = wei;
	pos[wei] = 0;
	tong[0] = 1;
	int now = 1;
	while(ansl != 1 || ansr != n) {
		wei = erfen(ansl , ansr , now);
		pos[wei] = now;
		tong[now] = 1;
		int newn = query(min(ansl , wei) , max(ansr , wei));
		if(wei < ansl) {for(int i = wei; i <= ansl; ++i) if(pos[i] == -1) stk[++top] = i;}
		else {for(int i = ansr; i <= wei; ++i) if(pos[i] == -1) stk[++top] = i;}
		for(int i = now; i < newn; ++i) {
			if(!top) break;
			if(!tong[i]) {
				pos[stk[top]] = i;
				top--;
				tong[i] = 1;
			}
		}
		ansl = min(ansl , wei);
		ansr = max(ansr , wei);
		now = newn;
	}
	int tot = 0;
	vector<int> ans;
	for(int i = 1; i <= n; ++i) {
		if(pos[i] == -1) {
			while(tong[tot]) tot++;
			pos[i] = tot;
			tot++;
		}
		ans.push_back(pos[i]);
	}
	return ans;
}