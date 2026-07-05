#include "perm.h"
#include<bits/stdc++.h>

using namespace std;

void init(int c,int t){
	
}

int n;

vector<pair<int,int>> ans;

void solve(int from,int to,int vl,int vr,int up){
//	cout<<"solve "<<from<<" "<<to<<" "<<vl<<" "<<vr<<" "<<up<<"\n";
	if(up==0){
		for(int i=from;i<to;i++){
			if(query(i,i)==1){
//				cout<<i<<" able on 0\n";
				ans[0]=make_pair(i,i);
				return;
			}
		}
		ans[0]=make_pair(to,to);
		return;
	}
	if(vl==-1){
		while(1){
			vl=query(from+1,to);
			if(vl==up+1){
//				cout<<from<<" noable\n";
				from++;
				vl=-1;
			}
			else{
//				cout<<from<<" able\n";
				break;
			}
		}
	}
	if(vr==-1){
		while(1){
			vr=query(from,to-1);
			if(vr==up+1){
//				cout<<to<<" noable\n";
				to--;
				vr=-1;
			}
			else{
//				cout<<to<<" able\n";
				break;
			}
		}
	}
	ans[max(vl,vr)]=make_pair(from,to);
	if(vl<vr){
		solve(from,to-1,vl,-1,vr-1);
	}
	else{
		solve(from+1,to,-1,vr,vl-1);
	}
}

vector<int> perm(int k){
	n=k;
	ans.clear();
	ans.resize(n);
	solve(0,n-1,-1,-1,n-1);
	vector<int> ret(n);
	unordered_set<int> uset;
	ret[ans[0].first]=0;
	for(int i=1;i<n;i++){
		if(ans[i]==make_pair(0,0)){
			assert(!uset.empty());
			ret[*uset.begin()]=i;
			uset.erase(uset.begin());
			ans[i]=ans[i-1];
		}
		else if(ans[i].first==ans[i-1].first){
			ret[ans[i].second]=i;
			for(int j=ans[i-1].second+1;j<ans[i].second;j++){
				uset.insert(j);
			}
		}
		else{
			ret[ans[i].first]=i;
			for(int j=ans[i].first+1;j<ans[i-1].first;j++){
				uset.insert(j);
			}
		}
	}
	return ret;
}
