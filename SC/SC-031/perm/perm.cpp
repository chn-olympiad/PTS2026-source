#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

typedef long long ll;
typedef long double ld;

void init(int c, int t){
	return;
}

std::vector<int> perm(int n){
	std::vector<int> res(n,n);
	std::vector<bool> flag(n,false);
	std::vector<std::pair<int,int> > vec; 
	int pl=n,lst=n+10,now;
	for(int i=1;i<n;i++){
		now=query(i,n-1);
		if(now<lst) lst=now,res[i-1]=now,flag[now]=true;
		else vec.push_back({now,i-1});
		if(now==0){
			pl=i-1;
			break;
		}
	}
	res[pl]=0;
	lst=n+10;
	for(int i=n-2;i>=pl;i--){
		now=query(0,i);
		if(now<lst) lst=now,res[i+1]=now,flag[now]=true;
		else vec.push_back({now,i+1});
	}
	sort(vec.begin(),vec.end());
	int num=1;
	for(auto i:vec){
		while(flag[num]) num++;
		res[i.second]=num++;
	}
	return res;
};

// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static