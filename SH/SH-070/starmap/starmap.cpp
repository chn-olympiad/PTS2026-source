#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int cc;

int e[510][510];

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    for(int i = 1;i <= n;i++){
        for(int j = 1;j <= n;j++){
            e[i][j] = 0;
        }
    }
    for(int i = 0;i < m;i++){
        if(u[i]>v[i]) swap(u[i],v[i]);
        e[u[i]][v[i]] = 1;
    }
}

void init(int c,int t){
    cc = c;
}
