#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
void init(int c,int t){
	
}
vector<int>e[N];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=0;i<m;i++){
		e[u[i]].push_back(v[i]);
		e[v[i]].push_back(u[i]);
	}
	report(n*(n-1)/2);
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

0 1
4 2 2 20
1 2
2 3

*/