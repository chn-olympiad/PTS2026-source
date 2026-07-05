//#include <bits/stdc++.h>
#include <bits/stdc++.h> 
#include "perm.h"
int a,b;
int ans[30010];
//bool vis[30010];

void init(int c,int t){
	a=c,b=t;
	return;
}
std::vector<int> perm(int n){
	 
	memset(ans,0,sizeof(ans));
	std::vector<int> res;
	int l=0,r=n-1;
	if(b==9||b==10){
		l=r=0;	
	}
	else{
		while(l<r){
			int mid=(l+r+1)/2;
			int tmp=query(mid,r);
			if(tmp==0) r=mid-1; 
			else l=mid;
		}
	}	
	int mx=1;int num=0;int cnt=0;
	int pos=l;
	while(1){
		int num1=0,num2=0;
		if(l>0){
			num1=query(0,r);
		}
		if(r<n-1) num2=query(l,n-1);
		if(num1>mx){
			//int t=l;
			int tmp=0;
			while((tmp=query(l,r))==mx){
				l--;
			} 
			ans[l]=++cnt;
			for(int i=l;i<=r&&cnt<tmp-1;i++){
				if(ans[i]||i==pos) continue;
				ans[i]=++cnt;
			} 
			mx=tmp;
		}
		else{
			//int t=r;
			int tmp=0;
			while((tmp=query(l,r))==mx) r++;
			ans[r]=++cnt;
			for(int i=r;i>=l&&cnt<tmp-1;i--){
				if(ans[i]||i==pos) continue;
				ans[i]=++cnt;
			}
			mx=tmp;
		}
		if(l==0&&r==n-1) break;
	}
	for(int i=0;i<=n-1;i++) res.push_back(ans[i]);
	return res;
}
