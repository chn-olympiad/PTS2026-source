#include "starmap.h"
#include<bits/stdc++.h>
#define L(i,l,r) for(int i(l);i<=(r);++i)
#define R(i,r,l) for(int i(r);i>=(l);--i)
using namespace std;
void init(int c, int t) {
    return;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    vector<int>du(n+1);
    L(i,0,m-1)++du[u[i]],++du[v[i]];
    int cnt=0;
    L(i,1,n)if(du[i]&1)++cnt;
    if(n&1)report(n*(n-1)/2-cnt/2);
    else report(n*(n-1)/2-(n-cnt)/2);
}

