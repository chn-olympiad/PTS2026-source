#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
namespace my_code{
	const int mxn = 3e4+10;
	int Sub, n, a[mxn], b[mxn], pre[mxn], suf[mxn];
	void init(int Sub0){
		Sub = Sub0;
	}
	int qry(int l, int r){
		return query(l - 1, r - 1) + 1;
	}
	vector<int> perm(int n0){
		n = n0;
		vector<int> res(n);
		int i, l, r, x, y;
		for(i = 1; i <= n; i++){
			a[i] = b[i] = 0;
		}
		for(i = 1, y = n + 1; i < n; i++){
			x = qry(i + 1, n);
//			printf("l %d %d\n", i, x);
			if(x < y){
				a[i] = x; b[x] = i;
				y = x;
				if(x == 1) break;
			}
		}
		if(i >= n){
			a[n] = 1; b[1] = n;
		}
		for(i = n, y = n + 1; i > b[1]; i--){
			x = qry(1, i - 1);
//			printf("r %d %d\n", i, x);
			if(x < y){
				a[i] = x; b[x] = i;
				y = x;
			}
		}
		for(i = 1; i <= b[1]; i++){
			pre[i] = (a[i] > 0 ? a[i] : pre[i - 1]);
		}
		for(i = n; i >= b[1]; i--){
			suf[i] = (a[i] > 0 ? a[i] : suf[i + 1]);
		}
		l = 1; r = n; i = n;
		while(l < r){
			while(l < b[1] && a[l] > 0) l++;
			while(r > b[1] && a[r] > 0) r--;
			if(l >= r) break;
			while(i > 0 && b[i] > 0) i--;
//			assert(i > 0);//
			if(l < b[1] && (r <= b[1] || pre[l] >= suf[r])){
				a[l] = i; b[i] = l;
			}else{
				a[r] = i; b[i] = r;
			}
		}
//		for(i = 1; i <= n; i++){
//			printf("a, b : %d %d %d\n", i, a[i], b[i]);
//		}
		for(i = 0; i < n; i++){
			res[i] = a[i + 1] - 1;
		}
		return res;
	}
}
void init(int Sub, int t){
	my_code::init(Sub);
}
vector<int> perm(int n){
	return my_code::perm(n);
}
