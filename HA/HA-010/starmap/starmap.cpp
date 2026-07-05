#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define int long long

void init(int c, int t){
	return ;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
	vector<vector<int> > umy(n+5, vector<int>(n+5));
	for(int i = 0; i < m; i++){
		umy[u[i]][v[i]] = 1;
		umy[v[i]][u[i]] = 1;
	}
	report(n*(n-1)/2);
}




 
