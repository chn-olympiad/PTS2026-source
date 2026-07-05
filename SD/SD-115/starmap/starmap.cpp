#include<bits/stdc++.h>
#include "starmap.h"
void init(int c,int t){
	return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	report(n*(n-1)/2-m%(k*(k-1)/2));
	for(int i=1;i<p-n-k-(m/2);i++){
		std::vector<int> s;
		for(int j=1;j<=k;j++){
			s.push_back((i*j+n*k-j)%n+1);
		}
		invert(s);
	}
}
