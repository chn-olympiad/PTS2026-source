#include "perm.h"
#include <bits/stdc++.h>

int a[30010];
void init(int c, int t){
	return;
}
std::vector<int> perm(int n){
	int p, minn = 0;
	memset(a, -1, sizeof(a));
	for(int i = 0;i < n;i++){
		if(query(i, i)){
			p = i;
			a[i] = 0;
			break;
		}
	}
	
	if(p == 0){
		int la = 0;
		for(int i = 1;i < n;i++){
			int m = query(0, i);
			if(m > minn + 1){
				a[i] = ++minn;
				int en = m - 1;
				for(int j = la + 1;j < i;j++){
					a[j] = en--;
				}
				la = i, minn = m - 1;
			}
		}
	} else {
		for(int len = 2;len < n;len++){
			for(int l = 0;l < n;l++){
				int r = l + len - 1;
				if(r < p || l > p) continue;
				int m = query(l, r);
				if(m > minn + 1){
					if(a[l] != -1) a[r] = ++minn;
					else a[l] = ++minn;
					for(int j = l;j <= r;j++){
						if(minn + 1 >= m) break;
						if(a[j] == -1){
							a[j] = ++minn;
						}
					}
				}
			}
		}
		
	}
	std::vector<int> ans;
	for(int i = 0;i < n;i++){
		if(a[i] == -1){
			a[i] = ++minn;
		}
		ans.push_back(a[i]);
	}
	return ans;
}
