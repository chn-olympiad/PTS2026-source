#include<bits/stdc++.h>
#include "starmap.h"

void init(int c, int t) {
    return;
}
bool ed[505][505];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    report(n*(n-1)/2);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++) ed[i][j]=0;
    }
    for(int i=0;i<u.size();i++){
        ed[u[i]][v[i]]=ed[v[i]][u[i]]=1;
    }
    if(k==2){
        int cnt=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(ed[i][j]==0){
                    invert(std::vector<int>{i,j});
                }
            }
        }
    }
}
