#include<bits/stdc++.h>
#include "perm.h"
#define int long long

using namespace std;


void init(int c,int t){
//	cout<<c<<' ';
//	cout<<t<<'\n';
//  ¹öÄ¾
	return; 
}

 

vector<int> perm(int n){
	map<int,int> vis1,vis2;
	int l=1,r=n;
	while(l<r){
		int mid=l+r>>1;
		cout<<l<<" "<<mid<<'\n';
		int x;
		cin>>x;
		if(x!=0)r=mid;
		else l=mid;
	}
	vis1[l]=0;
	vis2[0]=l;
	vector<int> ans;
	for(int i=0;i<n;i++){
		ans.push_back(i);
	}	
	return ans;
}

//////////////////signed main(){
////////////////	
//////////////	freopen("perm.in","r",stdin);
////////////	freopen("perm.out","w",stdout);
//////////	
////////	cin.tie(0),cout.tie(0);
//////	
////	return 0;
//} 
