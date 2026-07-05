#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int c,T,cas,a[30005],q[30005],vis[30005][21],dp[30005][21];
void init(int cc,int TT){
    c=cc,T=TT;
}
int calc(int l,int x){
    if(vis[l][x]==cas)return dp[l][x];
    vis[l][x]=cas;
    dp[l][x]=query(l,l+(1<<x)-1);
    return dp[l][x];
}
vector<int> perm(int n){
    cas++;
    for(int i=0;i<n;i++){
        q[i]=calc(i,0);
        if(q[i])a[i]=0;
        else a[i]=1;
    }
    for(int i=0;i<n;i++){
        for(int j=20;j>0;j--){
            if(i+(1<<j)-1<n){
                int x=calc(i,j);
                if(x!=(j!=1?calc(i,j):q[i]))a[i]=x-1;
            }
        }
        for(int j=20;j>0;j--){
            if(i-(1<<j)+1>=0){
                int x=calc(i-(1<<j)+1,j);
                if(x!=(j!=1?calc(i-(1<<j)+1,j):q[i]))a[i]=x-1;
            }
        }
    }
    vector<int> res;
    for(int i=0;i<n;i++)res.push_back(a[i]);
    return res;
}
/*
g++ day2/perm/grader.cpp perm/perm.cpp -o perm -std=gnu++14 -O2 -static
fu le zen me hai you jiao hu
hui bu liao yi dian
zen me bian yi a
zhe zhi ling zen me yi zhi bao cuo
zhe wen jian shu ru shu chu zhen de you yong ma
hai hao jin nian cai gao yi
*/