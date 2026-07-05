#include "perm.h"
#include <bits/stdc++.h>

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> ans(n);
	std::bitset<50005> vis;
	std::set<int> s;
	s.clear();
	for(int i=0;i<n;i++)s.insert(i),vis[i]=0;
	int last=-1;
	int pos0=0;
	for(int i=1;i<n;i++){
		int now=query(i,n-1);
		if(now!=last)ans[i-1]=now,vis[i-1]=1,last=now,s.erase(now);
		if(last==0)pos0=i-1;
		if(last==0)break;
	}
	last=-1;
	for(int i=n;i-1>pos0;i--){
		int now=query(0,i-2);
		if(now!=last)ans[i-1]=now,vis[i-1]=1,last=now,s.erase(now);
		//if(last==0)pos0=i-1;
		//if(last==0)break;
	}
	int lasti=ans[0],lastj=ans[n-1];
	int i=0,j=n-1;
	while(i<j){
		while(lasti>lastj){
			if(!vis[i]){
				ans[i]=*s.lower_bound(lasti);
				s.erase(s.lower_bound(lasti));
			}
			else lasti=ans[i];
			i++;
		}
		while(lasti<lastj){
			if(!vis[j]){
				ans[j]=*s.lower_bound(lastj);
				s.erase(s.lower_bound(lastj));
			}
			else lastj=ans[j];
			j--;
		}
	}
    return ans;
}
