#include<bits/stdc++.h>
#include"starmap.h"
#define ll long long
using namespace std;
const int N=500+10;
mt19937 rnd(367663'495469'571247ll);

int C;
void init(int c,int t){
	C=c;
    return;
}

vector<int> e[N];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=1;i<=n;++i) e[i].clear();
	for(int i=0;i<m;++i){
		e[u[i]].push_back(v[i]);
		e[v[i]].push_back(u[i]);
	}
	if(k==2){
		report(n*(n-1)/2);
		return;
	}
	int cd1=0;
	for(int i=1;i<=n;++i){
		cd1+=e[i].size()&1;
	}
	cd1/=2;
	if(n&1){
		report(n*(n-1)/2-cd1);
	}else{
		if(cd1<=n/2) report(n*(n-2)/2+cd1);
		else report(n*(n-1)/2-(cd1-n/2));
	}
	return;
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -Wall -Wextra -fsanitize=address,undefined
*/