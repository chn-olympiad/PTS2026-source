#include<bits/stdc++.h>
#include "starmap.h"
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define dep(i,r,l) for(int i=(r);i>=(l);--i)
using namespace std;

void init(int c,int t){return ;}

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	if(k==2){report(n*(n-1)/2);return ;}
	k=k*(k-1)/2;m%=k;
	report(n*(n-1)/2-min(m,k-m));
}