#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

void init(int c,int t){
    return;
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    vector<vector<int>>cho;
    vector<int>a(n);
    function<void(int,int)>dfs=[&](int now,int cnt){
        if (cnt==k&&now==n){
            cho.emplace_back(a);
            return;
        }
        if (now>=n)return;
        a[now]=1;
        dfs(now+1,cnt+1);
        a[now]=0;
        dfs(now+1,cnt);
    };
    dfs(0,0);
    return; 
}