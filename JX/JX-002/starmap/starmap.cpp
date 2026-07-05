#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t){
    return ;
}
bool e[12][12];
int a[12];
std::vector<int> s;
void dfs(int d,int k,int n,int pre){
    if(d>k){
        bool flg=1;
        for(int i=1;i<=k;i++){
            for(int j=i+1;j<=k;j++){
                if(e[a[i]][a[j]]){
                    flg=0;
                    break;
                }
            }
        }
        if(flg){
            s.clear();
            for(int i=1;i<=k;i++)s.push_back(a[i]);
            invert(s);
        }
    }
    else{
        for(int i=pre+1;i<=n;i++){
            if(e[i][pre])continue;
            a[d]=i;
            dfs(d+1,k,n,i);
        }
    }
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    if(n>400&&p==1ll*n*(n-1)/2&&k>5){
        report(m);
        return ;
    }
    report(n*(n-1)/2/k*k+m);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)e[i][j]=0;
    }
    for(int i=1;i<=n;i++)e[i][i]=1;
    for(int i=0;i<u.size();i++)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    dfs(1,k,n,0);
}