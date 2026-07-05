#include "perm.h"

#include<bits/stdc++.h>
using namespace std;

// #define deb(a...) [&](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)


void init(int c, int t) {
	return;
}
std::vector<int> perm(int n) {
	using pii=pair<int,int>;
	priority_queue<pii > pq;

	vector<int> p(n,-1);
	int sfm=n+1;
	for(int i=n-1;i--;){
		int va=query(0,i);
		if(va==sfm)pq.push({va,i+1});
		else sfm=va,p[i+1]=va;
		if(sfm==0)break;
	}
	if(sfm!=0)p[0]=0;
	int prm=n+1;
	for(int i=1;p[i-1]!=0;++i){
		int va=query(i,n-1);
		if(va==prm)pq.push({va,i-1});
		else prm=va,p[i-1]=va;
	}
	
	// for(int i=0;i<n;++i)cerr<<p[i]<<' ';
	// cerr<<'\n';

	set<int>cap;for(int i=0;i<n;++i)cap.insert(i);
	for(int i=0;i<n;++i)if(p[i]!=-1)cap.erase(p[i]);

	while(!cap.empty()){
		auto[va,i]=pq.top();pq.pop();
		auto mx=--cap.end();
		// deb(*mx);
		// assert(va <= *mx);

		cap.erase(mx);
		p[i]=*mx;
	}

	return p;
}
