#include<bits/stdc++.h>
#include "perm.h"
void init(int c,int t){
	return;
}
std::vector<int> perm(int n){
	std::vector<int>ans(n,-1);
	std::vector<bool>vis(n,0);
	std::vector<std::pair<int,std::pair<int,int> > >q;
	int lst=-1,lst1=1;
	for(int i=0;i<n-1;i++){
		int tmp=query(i+1,n-1);
		if(!i||tmp!=lst){
			ans[i]=tmp;
			vis[tmp]=1;
		}
		lst=tmp;
		if(tmp==0){
			lst1=i;
			break;
		}
	}
	for(int i=n-1;i>lst1;i--){
		int tmp=query(0,i-1);
		if(i==n-1||tmp!=lst){
			ans[i]=tmp;
			vis[tmp]=1;
		}
		lst=tmp;
		if(tmp==0) break;
	}
	for(int i=0;i<n;i++){
		if(ans[i]==-1){
			int j=i;
			while(ans[j]==-1) j++;
			q.push_back({-std::max(ans[i-1],ans[j]),{i,j-1}});
			i=j-1;
		}
	}
	sort(q.begin(),q.end());
	int i=n-1;
	for(std::pair<int,std::pair<int,int>>tmp:q){
		for(int k=tmp.second.first;k<=tmp.second.second;k++){
			while(vis[i]&&i) i--;
			ans[k]=i;vis[i]=1;
		}
	}
	return ans;
}
