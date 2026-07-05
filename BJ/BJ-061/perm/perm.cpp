#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
std::vector<int> QwQlpos[30005];
std::vector<int> perm(int n) {
    for(int i=0;i<n;i++) QwQlpos[i].clear();
    std::vector<int> p(n,0),premin(n,0),sufmin(n,0),lt(n,0),vis(n,0);
    premin[n-1]=0;
    sufmin[0]=0;
    int pos0=n-1;
    for(int i=1;i<n;i++){
        premin[i-1]=query(i,n-1);
        if(premin[i-1]==0){
            p[i-1]=0;
            pos0=i-1;
            break;
        }
    }
    p[pos0]=0;
    for(int i=pos0;i<n-1;i++){
        sufmin[i+1]=query(0,i);
    }
    for(int i=0;i<=pos0;i++) sufmin[i]=0;
    for(int i=pos0;i<n;i++) premin[i]=0;
    for(int i=0;i<n;i++) p[i]=-1;
    p[0]=premin[0];
    for(int i=1;i<n;i++){
        if(premin[i]!=premin[i-1]){
            p[i]=premin[i];
        }
    }
    p[n-1]=sufmin[n-1];
    for(int i=n-2;i>=0;i--){
        if(sufmin[i]!=sufmin[i+1]){
            p[i]=sufmin[i];
        }
    }
    for(int i=0;i<n;i++){
        if(p[i]!=-1){
            vis[p[i]]=1;
        }else{
            lt[i]=max(premin[i],sufmin[i]);
            QwQlpos[lt[i]].push_back(i);
        }
    }
    queue<int> Q;
    while(!Q.empty()) Q.pop();
    for(int i=0;i<n;i++){
        for(int x:QwQlpos[i]) Q.push(x);
        if(!vis[i]){
            p[Q.front()]=i;
            Q.pop();
        }
    }
    return p;
}
