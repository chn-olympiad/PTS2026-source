#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

vector <int> v;
set <int> s;

void init(int c,int t){
	return;
}
std::vector <int> perm(int n){
	v.clear(),s.clear();
	for(int i=0;i<n;i++) v.push_back(0),s.insert(i);
	int l=1,r=n-2;
	v[0]=query(1,n-1),v[n-1]=query(0,n-2);
	int x=v[0],y=v[n-1];
	s.erase(v[0]),s.erase(v[n-1]); 
	while(l<=r){
		if(v[l-1]<v[r+1]){
			int k=query(0,r-1);
			if(k==y) v[r]=*s.upper_bound(y);
			else v[r]=k,y=k;
			s.erase(v[r]);
			r--;
		}
		else{
			int k=query(l+1,n-1);
			if(k==x) v[l]=*s.upper_bound(x);
			else v[l]=k,x=k;
			s.erase(v[l]);
			l++;
		}
	}
	return v;
}
