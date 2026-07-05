#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 510;
void init(int c,int t){
    return;
}
bool e[N][N];
int p[N];
int maxn = 0;
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    for(int i = 0;i<m;i++){
        e[u[i]][v[i]] = 1;
        e[v[i]][u[i]] = 1;
    }
    maxn = m;
    report(n*(n-1)/2-min(m%k,k-m%k));
}
