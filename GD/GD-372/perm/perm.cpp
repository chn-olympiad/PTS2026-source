#include "perm.h"
#include <bits/stdc++.h>
const int N = 30050;
int n, m, i, j, k, x, y, l, r, e[N], f[N], s[N];


//int query(int l, int r){
//	printf("ask::%d %d\n", l, r);
//	scanf("%d", &r);
//	return r;
//}


void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    l = 0, r = n-1;
    for(i=0; i<n; i++) e[i] = f[i] = -1;
    while(l < r){
    	x = e[l] = ~e[l]?e[l]:query(l+1, r);
    	y = e[r] = ~e[r]?e[r]:query(l, r-1);
    	if(x < y){
    		while(1){
    			if(l == --r) break;
    			k = query(l, r-1);
    			if(k != y) break;
			}
    		e[r] = l!=r?k:0;
		}
    	else{
    		while(1){
    			if(++l == r) break;
    			k = query(l+1, r);
    			if(k != x) break;
			}
    		e[l] = l!=r?k:0;
		}
	}
	for(i=0; i<n; i++) if(~e[i]) f[e[i]] = i;
	for(k=i=0; i<n; i++) if(f[i] < 0) s[++k] = i;
	for(k=0, i=1; i<n; i++){
		if(f[i] < 0) continue;
		if(f[i] < l) while(f[i] < --l) e[l] = s[++k];
		if(f[i] > r) while(f[i] > ++r) e[r] = s[++k];
	}
	std::vector <int> t;
	for(i=0; i<n; i++) t.push_back(e[i]);
	return t;
}


//void work(){
//	scanf("%d", &n);
//	std::vector <int> t = perm(n);
//	for(auto p : t) printf("%d ", p);
//	puts("");
//}
//int main(){
//	int c, T;
//	scanf("%d%d", &c, &T);
//	init(c, T);
//	while(T--) work();
//	return 0;
//}
