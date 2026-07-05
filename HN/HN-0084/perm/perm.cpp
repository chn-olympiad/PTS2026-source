#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	vector<int> ans,vis;
	for(int i = 1;i <= n;i++){
		ans.push_back(-1);
		vis.push_back(0);
	}
	int p = n,s ;
	vector<pair<int,int> > ve;
	for(int i = 0;i < n-1;i++){
		int x = query(i+1,n-1);
		if(p!= x){
			ans[i] = x;
			vis[x] = 1;
			p = x;
		}else{
			ve.push_back(make_pair(p,i));
		}
		if(x == 0){
			s = i;
			break;
		}
	}
	p = n;
	for(int i = n-1;i > s;i--){
		int x = query(0,i-1);
		if(p!= x){
			ans[i] = x;
			vis[x] = 1;
			p = x;
		}else{
			ve.push_back(make_pair(p,i));
		}
	}
	sort(ve.begin(),ve.end());
	reverse(ve.begin(),ve.end());
	int u = n-1;
	for(int i = 0;i < ve.size();i++){
		while(vis[u]){
			u--;
		}
		ans[ve[i].second] = u;
		u--;
	}
    return ans;
}
