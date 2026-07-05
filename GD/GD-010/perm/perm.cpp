#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int,int) {
	return ;
}
vector<int>perm(int n) {
	vector<int> a(n),b(n),d(n,-1),Q;
	int p=n-1;
	for(int i=0;i<n-1;++i) {
		a[i]=query(i+1,n-1);
		if(!a[i]) { p=i; break; }
	}
	for(int i=n-1;i>p;--i) a[i]=query(0,i-1);
	vector<vector<int>> c(n);
	for(int i=0,z=n;i<p;++i) {
		if(a[i]<z) z=a[i],d[z]=i;
		else c[z].push_back(i);
	}
	for(int i=n-1,z=n;i>p;--i) {
		if(a[i]<z) z=a[i],d[z]=i;
		else c[z].push_back(i);
	}
	for(int i=n-1;~i;--i) {
		for(int x:c[i]) b[x]=Q.back(),Q.pop_back();
		if(~d[i]) b[d[i]]=i;
		else Q.push_back(i);
	}
	return b;
}
