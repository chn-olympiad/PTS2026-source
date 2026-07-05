#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t){
	return ;
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v){
	int K=(n-1)*n/2;
	if((K-m)%3==0){
		report(K);
		return ;
	}
	report(K-1);
	return ;
}
