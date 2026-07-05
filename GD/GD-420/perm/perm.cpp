#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#include "perm.h"

int query(int l ,int r);

void init(int c ,int t) {
	
}

vector<int> perm(int n) {
	if (n == 1) return vector<int>{0};
	
	vector<int> ans(n);
	priority_queue<int ,vector<int> ,greater<int> > q;
	
	int l = 0 ,r = n - 1;
	int ql = query(l + 1 ,r) ,qr = query(l ,r - 1) ,pre = n;
	
	while (l < r) {
		if (ql > qr) {
			ans[l++] = ql;
			for (int i = ql + 1;i < pre;i++) q.push(i);
			pre = ql;
			
			int lst = ql;
			while (l < r && (ql = query(l + 1 ,r)) == lst) ans[l++] = q.top() ,q.pop();
		} else {
			ans[r--] = qr;
			for (int i = qr + 1;i < pre;i++) q.push(i);
			pre = qr;
			
			int lst = qr;
			while (l < r && (qr = query(l ,r - 1)) == lst) ans[r--] = q.top() ,q.pop();
		}
	}
	ans[l] = 0;
	return ans;
}
