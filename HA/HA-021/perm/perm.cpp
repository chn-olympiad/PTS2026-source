#include<bits/stdc++.h>
#include "perm.h"
#define int long long

using namespace std;
const int N=3e4+6;

void init(int c,int t){
	return;
}

int ans[N];

void solve(int &x,int &l,int &r,int n){
	for(int i=l-1;i>=0;i--){
		int now=query(i,r)
		if(now>=x){
			l=i;
			ans[l]=x-1;
			x++;
			for(int j=l;j<=r;j++){
				if(now==x){
					x++;
					break;
				}	
				if(ans[j]<0){
					ans[j]=x-1;
					x++;
				}	
			}
			return;
		}
	}
	for(int i=r+1;i<n;i++){
		int now=query(l,i)
		if(now>=x){
			r=i;
			ans[r]=x-1;
			x++;
			for(int j=r;j>=l;j--){
				if(now==x){
					x++;
					break;
				}	
				if(ans[j]<0){
					ans[j]=x-1;
					x++;
				}	
			}
			return;
		}
	}
}

std::vector<int> perm(int n){
	vector<int> qy;
	int l,r;
	for(int i=0;i<n;i++){
		ans[i]=-1;
	}
	for(int i=0;i<n;i++){
		if(query(i,i)){
			ans[i]=0;
			l=i;
			r=i;
			break;
		}
	}
	int x=2;
	while(x<n){
		solve(x,l,r,n);
	}
	for(int i=0;i<n;i++){
		qy.push_back(ans[i]);
	}
	return qy;
}

