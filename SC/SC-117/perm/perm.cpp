#include<bits/stdc++.h>
#include "perm.h"
using namespace std;using ll=long long;
void init(int c,int t){}
vector<int> perm(int n){
	vector<int> ppre(n,0),psuf(n,0),p(n,-1);vector<bool> app(n,0);ppre[n-1]=psuf[0]=0;int pos0=n-1;
	for(int i=0;i<n-1;i++){
		ppre[i]=query(i+1,n-1);
		if(!ppre[i]){pos0=i;break;}
	}
	for(int i=pos0+1;i<n;i++)psuf[i]=query(0,i-1);
	for(int i=0;i<n;i++)if(!i||ppre[i]!=ppre[i-1])p[i]=ppre[i],app[p[i]]=1;
	for(int i=0;i<n;i++)if(i==n-1||psuf[i]!=psuf[i+1])p[i]=psuf[i],app[p[i]]=1;
	vector<int> Val;
	for(int i=0;i<n;i++)if(!app[i])Val.emplace_back(i);
	int L=0,R=n-1;
	while(!Val.empty()){
		while(p[L]!=-1)L++;
		while(p[R]!=-1)R--;
		if(max(ppre[L],psuf[R])<Val.back())(ppre[L]<psuf[R]?p[R]=Val.back():p[L]=Val.back());
		else (ppre[L]<psuf[R]?p[L]=Val.back():p[R]=Val.back());
		Val.pop_back();
	}
	return p;
}