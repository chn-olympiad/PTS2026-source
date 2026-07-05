#include <iostream>
#include <cstdio>
#include "perm.h"
using namespace std;
const int N = 30010;
int cas, n;
void init(int c, int t){
	cas = c;
	return;
}
vector<int> p(N);
int find(int x, int opt, int tl, int tr){
	int l, r, ans, mex;
	if(opt == 1){
		l = 0, r = tl-1;
		while(l <= r){
			int mid = (l+r)/2;
			mex = query(mid, tr);
			if(mex > x){ans = mid; l = mid+1;}
			else r = mid-1;
		}
	}
	else{
		l = tr+1, r = n-1;
		while(l <= r){
			int mid = (l+r)/2;
			mex = query(tl, mid);
			if(mex > x){ans = mid; r = mid-1;}
			else l = mid+1;
		}
	}
	return ans;
}
vector<int> perm(int read_n){
	n = read_n;
	int l = 0, r = n-1, ans, mex, i;
	for(i = 0;i < n;i++){
		p[i] = -1;
	}
	if(cas == 9 || cas == 10){
		l = r = 0;
		p[0] = 0;
	}else{
		while(l <= r){
			int mid = (l+r)/2;
			mex = query(l, mid);
			if(mex > 0){ans = mid; r = mid-1;}
			else l = mid+1;
		}
		l = r = ans;
		p[l] = 0;
	}
	for(int now = 1; now < n; now++){
		mex = query(l, r);
		i = l+1;
		while(mex >= now+1){
			while(p[i] != -1) i++;
			p[i] = now++;
		}
		mex = query(0, r);
		if(mex >= now+1){
			i = find(now, 1, l, r);
			p[i] = now;
			l = i;
		}else{
			i = find(now, 2, l, r);
			p[i] = now;
			r = i;
		}
	}
	return p;
}
