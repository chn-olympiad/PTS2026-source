#include<bits/stdc++.h>
#include "starmap.h"
#define N 20
using namespace std;
int x[N],cnt[(1<<18)+5];
vector<int>w,got;
void init(int c, int t){return;}
void starmap(int n,int m,int k,int p,vector<int>U,vector<int>V){
    if(n>=20){
        report(n*(n-1)/2);
        return;
    }
    w.clear();
    got.clear();
    for(int i=1;i<=n;i++)x[i]=0;
    for(int i=0;i<m;i++){
        x[U[i]]|=(1<<(V[i]-1));
        x[V[i]]|=(1<<(U[i]-1));
    }
    for(int i=1;i<(1<<n);i++){
        cnt[i]=cnt[i-(i&-i)]+1;
        if(cnt[i]==k)w.push_back(i);
    }
    while(1){
        int flag=0;
        for(int i=0;i<w.size();i++){
            int u=w[i],v=0;
            for(int j=1;j<=n;j++)if(u&(1<<(j-1)))v+=cnt[x[j]&u];
            v=v/2;
            if(k*(k-1)/2-v>v){
                for(int j=1;j<=n;j++)if(u&(1<<(j-1)))x[j]^=(u^(1<<(j-1)));
                got.push_back(w[i]);
                flag=1;
                break;
            }
        }
        if(!flag)break;
    }
    int ans=0;
    for(int i=1;i<=n;i++)ans+=cnt[x[i]];
    ans=ans/2;
    report(ans);
    for(int i=0;i<got.size();i++){
        vector<int>res;
        res.clear();
        for(int j=1;j<=n;j++)if(got[i]&(1<<(j-1)))res.push_back(j);
        invert(res);
    }
    return;
}
//Test 3 wrong answer,wow.
//Day 1 + Day 2 < NOIP ......
//2.5h AC T1 2.5h T2 T3 0pts.