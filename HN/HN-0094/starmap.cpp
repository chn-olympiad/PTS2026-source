#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int a[11][11];
int N,K;
long long Hash(){
    long long ans=0;
    for(int i=1;i<=N;i++){
        for(int j=i;j<=N;j++){
            ans*=2;
            ans+=a[i][j];
        }
    }
    return ans;
}
unordered_map<long long,int> ma;
int Max=0;
vector<vector<int> > vec,vecc;
void dfs(int dep){
    if(dep==0){
        return;
    }
    if(ma.find(Hash())!=ma.end() && ma[Hash()]>=dep){
        return;
    }
    ma[Hash()]=dep;
    int ans=0;
    for(int i=1;i<=N;i++){
        for(int j=1;j<i;j++){
            ans+=a[i][j];
        }
    }
    if(Max<ans){
        Max=ans;
        vecc=vec;
    }
    for(int i=0;i<(1<<N);i++){
        int num=0;
        vector<int> veca;
        for(int j=1;j<=N;j++){
            if((1<<j-1)&i){
                num++;
                veca.push_back(j);
            }
        }
        if(num!=K){
            continue;
        }
        for(int j=1;j<=N;j++){
            for(int k=1;k<=N;k++){
                if(((1<<j-1)&i) && ((1<<k-1)&i) && j!=k){
                    a[j][k]^=1;
                }
            }
        }
        vec.push_back(veca);
        dfs(dep-1);
        vec.pop_back();
        for(int j=1;j<=N;j++){
            for(int k=1;k<=N;k++){
                if(((1<<j-1)&i) && ((1<<k-1)&i) && j!=k){
                    a[j][k]^=1;
                }
            }
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    ma.clear();
    vec.clear();
    vecc.clear();
    N=n;
    K=k;
    Max=0;
    memset(a,0,sizeof(a));
    for(int i=0;i<m;i++){
        a[u[i]][v[i]]=1;
        a[v[i]][u[i]]=1;
    }
    dfs(p);
    report(Max);
    for(int i=0;i<vecc.size();i++){
        invert(vecc[i]);
    }
}