#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C;
void init(int c,int t){
	C=c;return;
}
vector<int>perm(int n){
	int l=0,r=n-1,p=-1;
	if(C>=9&&C<=10)p=-1;
	else{
		while(l<=r){
			int mid=(l+r)>>1;
			if(query(0,mid)==0)p=mid,l=mid+1;
			else r=mid-1;
		}
	}
	++p;set<int>s;
	vector<int>ans(n);
	l=r=p;int now=0;
	while(r-l+1<n){
		if(9<=C&&C<=10||query(l,n-1)>now+1){
			while(r<n-1){
				++r;
				int k=query(l,r);
				if(k>now+1){
					ans[r]=now+1;
					for(int i=now+2;i<k;++i){
						auto it=s.begin();
						ans[*it]=i;s.erase(it);
					}
					now=k-1;break;
				}
				else s.insert(r);
			}
		}
		else{
			while(l>0){
				--l;
				int k=query(l,r);
				if(k>now+1){
					ans[l]=now+1;
					for(int i=now+2;i<k;++i){
						auto it=s.begin();
						ans[*it]=i;s.erase(it);
					}
					now=k-1;break;
				}
				else s.insert(l);
			}
		}
	}
	return ans;
}
/*
TeamA$2026SX_Day2*AC~

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

0 1
6
4 2 3 5 0 1
*/
