#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int query(int l,int r);
void init(int c,int t){
    ;
}
vector<int> perm(int n){
    vector<int> vec,ze,vis;
    for(int i=0;i<n;i++) vis.push_back(0),vec.push_back(-1);
    int mx=n;
    for(int i=0;i<n;i++){
        int nxt=(i+1==n?0:query(i+1,n-1));
        if(mx==nxt) continue;
        vec[i]=nxt;
        mx=nxt;
        vis[nxt]=1;
        if(!mx) break;
    }
    mx=n;
    for(int i=n-1;i>=0;i--){
        if(vec[i]==0) break;
        int nxt=(i==0?0:query(0,i-1));
        if(mx==nxt) continue;
        vec[i]=nxt;
        vis[nxt]=1;
        mx=nxt;
    }
    for(int i=1;i<n;i++) if(!vis[i]) ze.push_back(i);
    int lf=0,rf=n-1;
    while(lf<rf){
        if(vec[lf]>vec[rf]){
            lf++;
            while(vec[lf]==-1){
                vec[lf]=ze.back();
                ze.pop_back();
                lf++;
            }
        }else{
            rf--;
            while(vec[rf]==-1){
                vec[rf]=ze.back();
                ze.pop_back();
                rf--;
            }
        }
    }
    return vec;
}