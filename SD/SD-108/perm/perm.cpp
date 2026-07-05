#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
}
vector<int> perm(int n){
	vector<int> ans(n,-1);
	set<int> s;
	for(int i=1;i<n;i++) s.insert(i);
	int mx = n,ptr = 0;
	for(int i=0;i<n;i++){
		int nowans = query(i+1,n-1);
		if(nowans!=mx){
			ans[i] = nowans;
			mx = nowans;
			s.erase(nowans);
		}
		if(mx==0){
			ptr = i;
			break;
		}
	}
	mx = n;
	for(int i=n-1;i>ptr;i--){
		int nowans = query(0,i-1);
		if(nowans!=mx){
			ans[i] = nowans;
			mx = nowans;
			s.erase(nowans);
		}
	}
	for(int i=0;i<ptr;i++){
		if(ans[i]==-1){
			ans[i] = *s.upper_bound(ans[i-1]);
			s.erase(ans[i]);
		}
	}
	for(int i=n-1;i>ptr;i--){
		if(ans[i]==-1){
			ans[i] = *s.upper_bound(ans[i+1]);
			s.erase(ans[i]);
		}
	}
	return ans;
}
