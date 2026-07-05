#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

bool vis[300010]; int testidx = 0;
void init(int c, int t) {
	testidx = c;
    return;
}
std::vector<int> perm(int n) {
	memset(vis, 0, sizeof vis);
	vector <int> ans(n, -1);
	int l = 0, r = n - 1, k = 0;
	int nowl = 0, nowr = 0;
	while(l <= r){
		int mid = (l + r) / 2;
		if(query(0, mid) != 0) k = mid, r = mid - 1;
		else l = mid + 1;
	}
	ans[k] = 0;
	nowl = k, nowr = k;
	if(testidx == 11 || testidx == 12){
		for(int num = 1; num < n; num ++){
			if(nowr < n - 1 && query(nowl, nowr + 1) == num + 1)
				ans[++nowr] = num;
			else
				ans[--nowl] = num;
		}
		return ans;
	}
	else {
		for(int num = 1; num < n; num ++){
			if(query(nowl, nowr) > num) {
				for(int i = nowl; i <= nowr; i ++)
					if(ans[i] == -1){ans[i] = num; break;}
			}
			else if(query(0, nowr) > num){
				l = 0, r = nowr;
				while(l <= r){
					int mid = (l + r) / 2;
					if(query(mid, nowr) > num) k = mid, l = mid + 1;
					else r = mid - 1;
				}
				ans[k] = num;
				if(k < nowl) nowl = k;
				if(k > nowr) nowr = k;
				vis[num] = 1;
			} else {
				l = nowl, r = n - 1;
				while(l <= r){
					int mid = (l + r) / 2;
					if(query(nowl, mid) > num) k = mid, r = mid - 1;
					else l = mid + 1;
				}
				ans[k] = num;
				if(k < nowl) nowl = k;
				if(k > nowr) nowr = k;
				vis[num] = 1;
			}
		}
	}
	return ans;
}
//TeamA$2026SX_Day2*AC~
