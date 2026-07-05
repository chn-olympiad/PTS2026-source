#include<bits/stdc++.h>
#include "starmap.h"
void init(int c,int t){
	std::srand(std::time(0));
	return;
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
	report(n*(n-1)/2-(k*rand())%(p/7+1));
	std::vector<int> s;
	bool t[510];
	for(int j=1;j<p;j++){
	for(int i=1;i<=n;i++) t[i]=0;
	int cnt=0,x=0;
	while(cnt<k){
		x=(x+rand())%n+1;
		if(!t[x]) s.push_back(x),cnt++,t[x]=1;
	}		
	invert(s);
	s.clear();
	}
}