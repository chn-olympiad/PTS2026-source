#include "perm.h"

void init(int c, int t) {
	return ; 
}
std :: vector<int> perm(int n) {
	int pos0, pos1; 
	std :: vector<int> ans; 
	int res[30010]; 
	bool vis[30010]; 
	int pos[30010]; 
	for(int i = 0; i<=n; i++) {
		vis[i] = 0; 
		pos[i] = 0; 
	}
	vis[0] = vis[1] = 1; 
	int l = 0, r = n-1; // 找 0;  
	while(l <= r) { 
		if(query(l, r) == 0) {
			pos0 = l - 1; 
			break; 
		} else if(l == r) {
			pos0 = l; 
			break; 
		}
		l++; 
	}
	// cout << pos0 << '\n'; 
	l = 0, r = n-1; // 找 1; (两次查找, 保证 0 在查找范围内) 
	bool fnd = false; 
	while(l <= pos0 && r >= pos0) { // 移动右边界; 
		if(query(l, r) == 1) {
			pos1 = r + 1; fnd = true; 
			break; 
		}
		r--; 
	}
	// cout << "debug : " << pos0 << '\n'; 
	if(!fnd) {  // 若右边未找到, 移动左边界, 进行第二次查找; 
		while(l <= pos0) {
			if(query(l, pos0) == 1) {
				pos1 = l - 1; fnd = true; 
				break; 
			}
			l++; 
		}
	}
	// cout << pos1 << '\n'; 
	l = std :: min(pos0, pos1); r = std :: max(pos0, pos1); // 0, 1 区间范围; 
	int val = query(l, r); 
	res[pos0] = 0; res[pos1] = 1; 
	// cout << l << ' ' << r << '\n'; 
	int dfu = query(0, n-1); 
	int lst = dfu; 
	int tmp = -1; 
	for(int i = 0; i<l; i++) { // 确定左侧答案 
		int now = query(i + 1, n-1); 
		if(now == lst) {
			res[i] = -1; 
		} else {
			res[i] = now; vis[now] = 1; 
		}
		lst = now; 
	}
	lst = query(0, r); 
	pos[lst-1] = 1; 
	for(int i = 0; i<l; i++) {
		int now = query(i+1, r); 
		pos[now-1] = 1; 
		if(now == lst) {
			tmp = lst - 1; 
		} else {
			if(res[i] != -1) continue; 
			if(!vis[tmp]) res[i] = tmp; 
			if(tmp != -1) vis[tmp] = 1; 
			tmp = -1; 
		}
	}
	lst = dfu; tmp = -1; 
	for(int i = n-1; i>r; i--) { // 确定右侧答案 
		int now = query(0, i-1);  
		if(now == lst) {
			res[i] = -1; 
		} else {
			res[i] = now; vis[now] = 1; 
		}
		lst = now; 
		// cout << i << " : " << tmp << '\n'; 
	}
	lst = query(l, n-1); 
	pos[lst-1] = 2; 
	for(int i = n-1; i>r; i--) {
		int now = query(l, i-1); 
		pos[now-1] = 2; 
		if(now == lst) {
			tmp = lst - 1; 
		} else {
			if(res[i] != -1) continue; 
			if(!vis[tmp]) res[i] = tmp; 
			if(tmp != -1) vis[tmp] = 1; 
			tmp = -1; 
		}
	}
	
	/*for(int i = 0; i<n; i++) {
		cout << res[i] << ' '; 
	} cout << '\n'; */
	int m = l; 
	for(int i = 2; i<n; i++) {
		if(i < val && m < r) {
			res[++m] = i; 
			vis[i] = 1; 
		}
	}
	std :: vector<int> avi; 
	
	for(int i = 0; i<n; i++) {
		if(!vis[i]) {
			avi.push_back(i); 
		}
	}
	/*for(int i = 0; i<n; i++) {
		cout << i << " : " << vis[i] << '\n'; 
	}*/
	int ind = 0; 
	for(int i = 0; i<n; i++) {
		if(res[i] == -1 || ((l < i && i < r) && res[i] == 0)) {
			res[i] = avi[ind++]; 
		}
		ans.push_back(res[i]); 
	}
	
	
	
	return ans; 
}
/*
 * g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
 *
 *
 */

