//邓洛克 SN-1006 西安市铁一中学 
#include "perm.h"
#include<bits/stdc++.h>
#define int long long
using namespace std;
void init(int c,int t){
	return;
}
vector<int> perm(int n){
	int a[30005],d[30005],m = 0,l,r,z,L,R,o;
	memset(a,-1,sizeof(a));
	l = 1,r = n,z = 0;
	while(l <= r){
		int mid = (l + r) >> 1;
		if(query(1ll,mid) > 0){
			z = mid;
			r = mid - 1;
		}
		else{
			l = mid + 1;
		}
	}
	a[z] = 0;
	L = R = z;
	for(int i = 1;i < n;i++){
		if(query(L,R) > i){
			a[d[m--]] = i;
			continue;
		}
		l = 1,r = L - 1,o = -1;
		while(l <= r){
			int mid = (l + r) >> 1;
			if(query(mid,R) > i){
				o = mid;
				l = mid + 1;
			}
			else{
				r = mid - 1;
			}
		}
		if(o == -1){
			l = R + 1,r = n;
			while(l <= r){
				int mid = (l + r) >> 1;
				if(query(L,mid) > i){
					o = mid;
					r = mid - 1;
				}
				else{
					l = mid + 1;
				}
			}
		}
		a[o] = i;
		if(o < L){
			for(int j = o + 1;j < L;j++){
				d[++m] = j;
			}
			L = o;
		}
		if(o > R){
			for(int j = R + 1;j < o;j++){
				d[++m] = j;
			}
			R = o;
		}
	}
	vector<int> res;
	for(int i = 1;i <= n;i++){
		res.push_back(a[i]);
	}
	return res;
}
