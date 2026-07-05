#include "perm.h"
#include <algorithm>
#include <set>

int C, T;
void init(int c, int t) {
	C = c, T = t;
    return;
}
int query0(int n){
	int l = 0, r = n - 1;
	while(l < r) {
		int mid = (l + r) >> 1;
		if (query(l, mid) > 0) r = mid;
		else l = mid + 1;
	}
	return l;
}
int queryL(int n, int L, int R, int x) {
	int l = 0, r = L - 1;
	while (l < r) {
		int mid = (l + r + 1) >> 1;
		if (query(mid, R) > x) l = mid;
		else r = mid - 1;
	}
	return l;
}
int queryR(int n, int L, int R, int x) {
	int l = R + 1, r = n - 1;
	while (l < r) {
		int mid = (l + r) >> 1;
		if (query(L, mid) > x) r = mid;
		else l = mid + 1;
	}
	return l;
}
namespace solver1{
std::vector<int> perm(int n) {
	std::vector<int> ans(n), pre(n), suf(n);
	std::set<int> stk;
	for (int i = 0; i < n; ++i) ans[i] = -1;
	for (int i = 0; i < n; ++i) stk.insert(i);
	int p0 = 9 <= C && C <= 10 ? 0 : query0(n);
	ans[p0] = 0;
	int lst = -1;
	for (int i = 0; i < p0; ++i){
		pre[i] = (i + 1 < n ? query(i + 1, n - 1) : 0);
		if (pre[i] != lst) ans[i] = pre[i];
		lst = pre[i];
	}
	lst = -1;
	for (int i = n - 1; i > p0; --i) {
		suf[i] = (i - 1 >= 0 ? query(0, i - 1) : 0);
		if (suf[i] != lst) ans[i] = suf[i];
		lst = suf[i];
	}
	for (int i = 0; i < n; ++i) if (ans[i] != -1) stk.erase(ans[i]);
	for (int i = 0; i < n; ++i) {
		if (ans[i] != -1) continue;
		auto p = stk.lower_bound(std::max(pre[i], suf[i]));
		ans[i] = *p;
		stk.erase(p);
	}
    return ans;
}
};
namespace solver2{
std::vector<int> perm(int n){
	std::vector<int> ans(n);
	for (int i = 0; i < n; ++i) ans[i] = -1;
	int L, R;
	int p0 = query0(n);
	ans[p0] = 0;
	L = R = p0;
	for (int i = 1; i < n;){
		int tmp = query(0, R);
		int p;
		if (tmp > i) 
			L = p = queryL(n, L, R, i);
		else 
			R = p = queryR(n, L, R, i);
		ans[p] = i++;
		if (i > n) break;
		tmp = query(L, R);
		if (tmp > i) {
			for (int j = L, k = i; j < R && k < tmp; ++j)
				if (ans[j] == -1)
					ans[j] = k++;
			i = tmp;
		}
	}
    return ans;	
}
};
namespace solver3{
std::vector<int> perm(int n) {
	std::vector<int> ans(n), pre(n), suf(n);
	std::set<int> stk;
	for (int i = 0; i < n; ++i) ans[i] = -1;
	for (int i = 0; i < n; ++i) stk.insert(i);
	int p0 = query0(n);
	ans[p0] = 0;
	int lst = -1;
	if (p0 - 1 < n - 1 - p0){
		for (int i = 0; i < p0; ++i){
			pre[i] = (i + 1 < n ? query(i + 1, n - 1) : 0);
			ans[i] = pre[i];
			lst = pre[i];
		}
		for (int i = 0; i < n; ++i) if (ans[i] != -1) stk.erase(ans[i]);
		for (int i = p0 + 1; i < n; ++i) {
			auto p = stk.begin();
			ans[i] = *p;
			stk.erase(p);
		}
	} else {
		for (int i = n - 1; i > p0; --i) {
			suf[i] = (i - 1 >= 0 ? query(0, i - 1) : 0);
			ans[i] = suf[i];
			lst = suf[i];
		}
		for (int i = 0; i < n; ++i) if (ans[i] != -1) stk.erase(ans[i]);
		for (int i = 0; i < p0; ++i) {
			auto p = stk.rbegin();
			ans[i] = *p;
			stk.erase(*p);
		}
	}
    return ans;
}
};
std::vector<int> perm(int n) {
	if (13 <= C && C <= 14) 
		return solver2::perm(n);
	if (11 <= C && C <= 12)
		return solver3::perm(n);
	return solver1::perm(n);
}
