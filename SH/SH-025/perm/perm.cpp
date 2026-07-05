#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+9;
void init(int c,int t){
	return;
}
int pos,lv[N],rv[N];
vector <int> ans;
set <int> s;
vector <int> perm(int n){
	set <int>().swap(s);
	for(int i=0;i<n;i++) lv[i]=rv[i]=0,s.insert(i);
	ans.resize(n);
	for(int i=n-2;i>=0;i--){
		lv[i]=query(0,i);
		if(!lv[i]){
			pos=i+1;
			for(int j=pos;j>0;j--) rv[j]=query(j,n-1);
			break;
		}
	}
	if(lv[0]) pos=0;
	lv[n-1]=rv[0]=n;
	ans[pos]=0;
	s.erase(pos);
	int l=pos,r=pos,now=1;
	while(now<n){
		int x=min(lv[r],rv[l]);
		for(int i=now;i<x;i++){
			auto it=s.lower_bound(l);
			ans[*it]=i;
			s.erase(it);
		}
		if(x==n) break;
		if(rv[l]==x){
			while(1){
				l--;
				if(rv[l]>x){
					ans[l]=x;
					s.erase(l);
					break;
				}
			}
		}
		else {
			while(1){
				r++;
				if(lv[r]>x){
					ans[r]=x;
					s.erase(r);
					break;
				}
			}
		}
		now=x+1;
	}
	//cout<<l<<' '<<r<<' '<<now<<' '<<s.size()<<'\n';
	//assert(!s.size());
	return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static