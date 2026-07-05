#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 7;
int ans[N], pre[N], suf[N], lim[N];
struct SGT{
	#define ls (x << 1)
	#define rs ((x << 1) | 1)
	#define mid ((l + r) >> 1)
	int sum[N << 2];
	void build(int x, int l, int r){
		if(l == r){
			sum[x] = 1;
			return;
		}
		build(ls, l, mid);
		build(rs, mid + 1, r);
		sum[x] = sum[ls] + sum[rs];
	}
	int qur(int x, int l, int r, int ql, int qr){
		if(ql <= l && r <= qr) return sum[x];
		int res = 0;
		if(ql <= mid) res += qur(ls, l, mid, ql, qr);
		if(mid < qr) res += qur(rs, mid + 1, r, ql, qr);
		return res;
	}
	int kth(int x, int l, int r, int k){
		if(l == r) return l;
		if(sum[ls] >= k) return kth(ls, l, mid, k);
		return kth(rs, mid + 1, r, k - sum[ls]);
	}
	int nxt(int x, int n){
		int res = qur(1, 0, n - 1, 0, x);
		return kth(1, 0, n - 1, res + 1);
	}
	void del(int x, int l, int r, int q){
		if(l == r){
			sum[x] = 0;
			return;
		}
		if(q <= mid) del(ls, l, mid, q);
		else del(rs, mid + 1, r, q);
		sum[x] = sum[ls] + sum[rs];
	}
	#undef mid
} sgt;
void init(int c, int t){
	return;
}
vector<int> perm(int n){
	for(int i = 0; i < n; i ++){
		ans[i] = -1;
		pre[i] = suf[i] = 0;
	}
	int mid = -1;
	pre[0] = suf[n - 1] = n;
	for(int i = 1; i < n; i ++){
		pre[i] = query(i, n - 1);
		if(pre[i] == 0){
			mid = i - 1;
			break;
		}
	}
	if(mid == -1) mid = n - 1;
	for(int i = n - 2; i >= mid; i --){
		suf[i] = query(0, i);
	}
	for(int i = 1; i < n; i ++){
		if(pre[i] != pre[i - 1]){
			ans[i - 1] = pre[i];
		}
	}
	for(int i = n - 1; i >= 0; i --){
		if(suf[i] != suf[i + 1]){
			ans[i + 1] = suf[i];
		}
	}
	for(int i = 0; i < n; i ++) lim[i] = max(pre[i], suf[i]);
	sgt.build(1, 0, n - 1);
	for(int i = 0; i < n; i ++){
		if(ans[i] != -1) sgt.del(1, 0, n - 1, ans[i]);
	}
	for(int i = 0; i < n; i ++){
		if(ans[i] == -1){
			ans[i] = sgt.nxt(lim[i] - 1, n);
			sgt.del(1, 0, n - 1, ans[i]);
		}
	}
	vector<int> res;
	for(int i = 0; i < n; i ++) res.push_back(ans[i]);
	return res;
}
