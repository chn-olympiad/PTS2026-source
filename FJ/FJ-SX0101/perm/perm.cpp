#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int c,t,n;
vector<int> q;

void init(int c,int t){
    return ;
}

int query(int l,int r){
    int s[105];
    memset(s,0,sizeof(s));
    for(int i=l;i<=r;i++){
        s[q[i]]=1;
    }
    for(int i=0;i<n;i++){
        if(!s[i])return i;
    }
}

vector<int> perm(int n){
    vector<int> p;
    for(int i=1;i<=n;i++){
        p.push_back(i);
    }
    query(n,n-1);
    query(0,1);
    return p;
}

