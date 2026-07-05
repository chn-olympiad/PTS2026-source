#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int s[100001];
int wz[100001];
int bh;
void init(int c, int t){
	bh=c;
	return;
}
int cx[100001];
void js1(const int a){
	for(int v=1;v<=a;++v){
		s[v]=-1;
		wz[v]=0;
	}
	int l=a-1,z,zz;
	while(l){
		cx[l]=query(0,l-1);
		if(cx[l]==0){
			break;
		}
		--l;
	}
	++l;
	int r=l;
	s[l]=0;
	if(l<a)z=cx[l];
	for(int v=l+1;v<a;++v){
		zz=cx[v];
		if(zz>z){
			s[v]=z;
			z=zz;
		}
	}
	if(l<a)s[a]=z;
	if(l>1)z=query(l-1,a-1);
	for(int v=l-1;v>1;--v){
		zz=query(v-1,a-1);
		if(zz>z){
			s[v]=z;
			z=zz;
		}
	}
	if(l>1)s[1]=z;
	for(int v=1;v<=a;++v){
		if(s[v]>-1)wz[s[v]]=v;
	}
	z=0;
	for(int v=1;v<=a;++v){
		if(wz[v]){
			while(wz[v]<l){
				--l;
				if(s[l]==-1){
					while(wz[z]){
						++z;
					}
					wz[z]=l;
					s[l]=z;
				}
			}
			while(wz[v]>r){
				++r;
				if(s[r]==-1){
					while(wz[z]){
						++z;
					}
					wz[z]=r;
					s[r]=z;
				}
			}
		}
	}
	return;
}
std::vector<int> perm(int n){
	js1(n);
	vector<int>cc;
	for(int v=1;v<=n;++v){
		cc.push_back(s[v]);
	}
	return cc;
}