#include<bits/stdc++.h>
#include "starmap.h"

void init(int c, int t) {
    return;
}

int N;
int a[9][9];

std::vector<std::vector<int> > li;
int use[1000];

void put(int x){
    int k=li[x].size();
    use[x]^=1;
    for(int i=0;i<k;i++){
        for(int j=i+1;j<k;j++){
            a[li[x][i]][li[x][j]]^=1;
        }
    }
    return;
}
int eval(){
    int ans=0;
    for(int i=1;i<=N;i++){
        for(int j=i+1;j<=N;j++) ans+=a[i][j];
    }
    return ans;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    N=n;
    memset(a,0,sizeof(a));
    memset(use,0,sizeof(use));
    for(int i=0;i<m;i++){
        if(u[i]>v[i]) std::swap(u[i],v[i]);
        a[u[i]][v[i]]=1;
    }
    li.clear();
    for(int i=0;i<(1<<n);i++){
        if(__builtin_popcount(i)==k){
            std::vector<int> vec;
            for(int j=0;j<n;j++){
                if((i>>j)&1) vec.push_back(j+1);
            }
            li.push_back(vec);
        }
    }
    std::mt19937 rng(0);
    int oa=0,na=0;
    for(int i=1;i<=10000;i++){
        oa=eval();
        int p=rng()%3+1;
        std::vector<int> now;
        for(int x=0;x<p;x++){
            now.push_back(rng()%li.size());
            put(now.back());
        }
        int na=eval();
        if(na<oa){
            for(int x=0;x<p;x++) put(now[x]);
        }
    }
    report(eval());
    for(int x=0;x<li.size();x++){
        if(use[x]) invert(li[x]);
    }
    return;
}
