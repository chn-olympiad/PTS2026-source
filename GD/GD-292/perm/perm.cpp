#include "perm.h"

void init(int c, int t) {
	// 我去今天 T1 这么水？ 
	// 首先二分找 0 
	// 然后对 [0, idx] ~ [0, n - 1]，[idx, n - 1] ~ [0, n - 1] 分别查询，改变的 P_i 一定知道，剩下的随便填 
	// 减掉重复的一次恰好查 n 次 
	// log n 次找 0 即可 
	// 但不需要，注意到 [0, idx] ~ [0, n - 1] 反向遍历可以顺便把 0 找了 
	// 这就满了？才 36min 啊，这不比 CF Div.2 E 水 
	// 哦多了一次是吧，问题不大，待会再看 
	// 哦不能随便填，必须比两端都大 
	// 没事，小问题 
	// 现在是 91.7222 分 
	// 还得省一次询问 
	// ？！省一！？ 
	// 欸等等我查询 [0, n - 1] 干嘛我有病吗 
	// 好了这下满了 
	return;
}
std::vector<int> perm(int n) {
	std::vector <int> ans(n, -1);
	std::vector <int> query1(n + 5), query2(n + 5);
	int idx = 0;
	query2[0] = query1[n - 1] = n;
	for(int i = n - 2; i >= 0; i--){
		query1[i] = query(0, i);
		if(query1[i] == 0){
			idx = i + 1;
			break;
		}
	}
	ans[idx] = 0;
	for(int i = 1; i <= idx; i++){
		query2[i] = query(i, n - 1);
	}
	std::vector <int> vis(n + 5);
	std::vector <int> l1 = {idx}, l2 = {0}, r1 = {idx}, r2 = {0};// 不知道能不能用 pair，不管了 
	for(int i = idx + 1; i < n; i++){
		if(query1[i] != query1[i - 1]){
			l1.push_back(i), l2.push_back(query1[i - 1]);
			ans[i] = query1[i - 1];
			vis[ans[i]] = 1;
		}
	}
	for(int i = idx - 1; i >= 0; i--){
		if(query2[i] != query2[i + 1]){
			r1.push_back(i), r2.push_back(query2[i + 1]);
			ans[i] = query2[i + 1];
			vis[ans[i]] = 1;
		}
	}
	int ll = 1, rr = 1, cur = 1;
	while(cur < n && vis[cur]) cur++;
	while(ll < int(l1.size()) && rr < int(r1.size())){
		if(l2[ll] < r2[rr]){
			for(int i = l1[ll - 1] + 1; i < l1[ll]; i++){
				ans[i] = cur;
				vis[cur] = 1;
				while(cur < n && vis[cur]) cur++; 
			}
			ll++;
		}else{
			for(int i = r1[rr] + 1; i < r1[rr - 1]; i++){
				ans[i] = cur;
				vis[cur] = 1;
				while(cur < n && vis[cur]) cur++; 
			}
			rr++;
		}
	}
	while(ll < int(l1.size())){
		for(int i = l1[ll - 1] + 1; i < l1[ll]; i++){
			ans[i] = cur;
			vis[cur] = 1;
			while(cur < n && vis[cur]) cur++; 
		}
		ll++;
	}
	while(rr < int(r1.size())){
		for(int i = r1[rr] + 1; i < r1[rr - 1]; i++){
			ans[i] = cur;
			vis[cur] = 1;
			while(cur < n && vis[cur]) cur++; 
		}
		rr++;
	}
	return ans;
}
