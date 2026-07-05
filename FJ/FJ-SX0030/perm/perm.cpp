#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=6e5+5;
vector<int>ans;
int vi[N];
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n){
	ans.clear();
	for(int i=0;i<n;i++){
		ans.push_back(-1);
		vi[i]=0;
	}
	ans[0]=query(1,n-1);
	ans[n-1]=query(0,n-2);
	vi[ans[0]]=1;
	vi[ans[n-1]]=1;
	int l=0,r=n-1,L=ans[0],R=ans[n-1],tt=n-1,maxx=max(L,R);
	while(l<r-1){
		if(L<R){
			r--;
			int res=query(l,r-1);
			if(res==maxx){
				while(vi[tt]==1){
					tt--;
				}
				ans[r]=tt;
				vi[tt]=1;
			}
			else{
				ans[r]=res;
				R=res;
				vi[res]=1;
				maxx=max(L,R);
			}
		}
		else{
			l++;
			int res=query(l+1,r);
			if(res==maxx){
				while(vi[tt]==1){
					tt--;
				}
				ans[l]=tt;
				vi[tt]=1;
			}
			else{
				ans[l]=res;
				L=res;
				vi[res]=1;
				maxx=max(L,R);
			}
		}
	}
	return ans;
}
