#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
void init(int c,int t){
	return;
}
vector<int>perm(int n){
	map<pair<int,int>,int>mp;
	int k;
	for(int i=0;;i++){
		if(i==n-1){
			k=n-1;
			break;
		}
		mp[{i+1,n-1}]=query(i+1,n-1);
		if(!mp[{i+1,n-1}]){
			k=i;
			break;
		}
	}
	for(int i=k;i<n-1;i++)mp[{0,i}]=query(0,i);
	mp[{0,n-1}]=n;
	vector<int>a(n,0),b;
	int l=k,r=k,p1=mp[{0,k}],p2=mp[{k,n-1}];
	for(int i=1;i<n;i++){
		if(p1>i&&p2>i){
			a[b.back()]=i;
			b.pop_back();
			continue;
		}
		if(p1>i){
			while(1){
				p2=mp[{--l,n-1}];
				if(p2>i)break;
				b.push_back(l);
			}
			a[l]=i;
		}else{
			while(1){
				p1=mp[{0,++r}];
				if(p1>i)break;
				b.push_back(r);
			}
			a[r]=i;
		}
	}
	return a;
}
