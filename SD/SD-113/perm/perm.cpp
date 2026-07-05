#include "perm.h"
#include <bits/stdc++.h> 
using namespace std;

const int N = 30005;
bool FLA, FLB, FLT, FLC;
int w[N], vis[N], a[N], tot;

void init(int c, int t) {
	if(c >= 9 && c <= 10) FLA = 1;
	if(c >= 11 && c <= 12) FLB = 1;
	if(c >= 13 && c <= 14) FLC = 1;
	if(c <= 3) FLT = 1;
}

std::vector<int> perm(int n) {
	tot = 0;
	if(FLA) {
		vector<int> res;
		for(int i = 0; i < n; i++) {
			w[i] = query(0, i);
			res.push_back(0);
		}
		priority_queue<int> pq;
		for(int i = 1; i < n; i++) {
			pq.push(i);
			if(w[i] > w[i - 1]) {
				for(int j = w[i - 1]; j < w[i]; j++) {
					int k = pq.top();
					pq.pop();
					res[k] = j;
				}
			}	
		}
		return res;
	} else if(FLB) {
		vector<int> res;
		for(int i = 0; i < n; i++) {
			w[i] = query(0, i);
			res.push_back(0);
		}
		for(int i = 0; i < n; i++) {
			if(w[i] > 0) {
				res[i] = 0;
				for(int j = i + 1; j < n; j++) {
					vis[w[j - 1]] = 1;
					res[j] = w[j - 1];
				}
				int num = 1;
				for(int j = i - 1; j >= 0; j--) {
					while(vis[num]) num++;
					res[j] = num, num++;
				}
				for(int j = 0; j < n; j++) vis[j] = 0;
				return res;
			}
		}
	} else if(FLC) {
		vector<int> ans, tmp;
		for(int i = 0; i < n; i++) ans.push_back(0);
		int L = 0, R = n - 1, mid, res = 0;
		while(L <= R) {
			mid = L + R >> 1;
			if(query(0, mid) > 0) R = mid - 1, res = mid;
			else L = mid + 1;
		}
		int l, r, now = 1, resn;
		l = r = res;
		while(now < n) {
			if(query(l, n - 1) > now){
				L = r + 1, R = n - 1;
				while(L <= R) {
					mid = L + R >> 1;
					int num = query(l, mid);
					if(num > now) res = mid, resn = num, R = mid - 1;
					else L = mid + 1;
				}
				for(int i = r + 1; i < res; i++) tmp.push_back(i);
				ans[res] = now;
				for(int i = now + 1; i < resn; i++) {
					int np = (tmp.back());
					tmp.pop_back();
					ans[np] = i;
				}
				now = resn, r = res;
			} else {
				L = 0, R = l - 1;
				while(L <= R) {
					mid = L + R >> 1;
					int num = query(mid, r);
					if(num > now) res = mid, resn = num, L = mid + 1;
					else R = mid - 1;
				}
				for(int i = l - 1; i > res; i--) tmp.push_back(i);
				ans[res] = now;
				for(int i = now + 1; i < resn; i++) {
					int np = tmp.back();
					tmp.pop_back();
					ans[np] = i;
				}
				now = resn, l = res;
			}
		}
		return ans;
	} else {
		vector<int> ans, tmp;
		for(int i = 0; i < n; i++) ans.push_back(0);
		int L = 0, R = n - 1, mid, res = 0;
		while(L <= R) {
			mid = L + R >> 1;
			if(query(0, mid) > 0) R = mid - 1, res = mid;
			else L = mid + 1;
		}
		int l, r, now = 1, resn;
		l = r = res;
		while(now < n) {
			if(query(l, n - 1) > now){
				res = r + 1;
				while(res <= n - 1) {
					resn = query(l, res);
					if(resn > now) break;
					res++;
				}
				for(int i = r + 1; i < res; i++) tmp.push_back(i);
				ans[res] = now;
				for(int i = now + 1; i < resn; i++) {
					int np = (tmp.back());
					tmp.pop_back();
					ans[np] = i;
				}
				now = resn, r = res;
			} else {
				res = l - 1;
				while(res >= 0) {
					resn = query(res, r);
					if(resn > now) break;
					res--;
				}
				for(int i = l - 1; i > res; i--) tmp.push_back(i);
				ans[res] = now;
				for(int i = now + 1; i < resn; i++) {
					int np = tmp.back();
					tmp.pop_back();
					ans[np] = i;
				}
				now = resn, l = res;
			}
		}
		return ans;
	}
}
//昨天差点长且一个紫，今天放了两个交互，苦命。

//我们首先发现这个mex查询我们好像做过很多次 
//回忆一下它是怎么做的 
//首先对于这个数列找到0点
//然后往左依次找更大的点，这需要二分
//这样的查询复杂度是O(n log n)的。
//可以得到很少的分数。
//但是这个是排列，排列一种元素只会出现一次，那怎么做。
//我们的查询必须包括0，否则是无用的。
//性质AB都会了，然后呢？
//A就是查[0,k]即可 
//B依次确定两侧  
//C二分随便水过去
//15 + 25 / 2 + 10 + 10 + 10 + 30 / 4 = 65。
//666还有第二关，B怎么也是交互，还是个困难凸轮。 
//和一位。摆了。
//兵败如山倒吗。
//啊。啊，这是人类啊。
//没有人类了，bro也没杀人，游戏结束了。
//直接扩展区间好像是O(N)的。 
//老爸到了。
//昨天差点场且了紫，要不补一下吧。
//recollector.cpp
//维护每个节点的链长和概率
//[40, 70] + 15 + 8 + 85 + 0 + 0 = [128, 158]。 
//Goodbye, SX2026. 
