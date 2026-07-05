#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=2e5+10;
void init(int c,int t);
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v);

int deg[N];

void init(int c,int t){
    return;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    int ans=0;
    for(auto i:u) deg[i]++;
    for(auto i:v) deg[i]++;
    for(int i=1;i<=n;i++){
        deg[i]+=((n-1-deg[i])/(k-1))*(k-1);
        ans+=deg[i];
    }

    report(ans/2);
}
