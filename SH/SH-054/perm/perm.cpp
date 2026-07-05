#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

int C,T;

void init(int c,int t){
    C=c;T=t;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
int res[30010];
int lr[30010];//L=1
int rr[30010];//R=1
bool vis[30010];
int zp;
priority_queue< pair<int,int> > unsure;

vector<int> perm(int n){
    zp=1;
    for(int i=0;i<n;i++) vis[i]=false;
    for(int i=n;i>1;i--){
        rr[i]=query(0,i-2);
        if(rr[i]==0){
            zp=i;
            break;
        }
    }
    if(zp>1){
        for(int i=1;i<zp;i++){
            lr[i]=query(i,n-1);
        }
    }
    res[zp]=0;
    vis[0]=true;
    for(int i=1;i<zp;i++){
        if(lr[i]!=lr[i-1]){
            res[i]=lr[i];
            vis[res[i]]=true;
        }
        else unsure.push({lr[i],i});
    }
    for(int i=n;i>zp;i--){
        if(rr[i]!=rr[i+1]){
            res[i]=rr[i];
            vis[res[i]]=true;
        }
        else unsure.push({rr[i],i});
    }
    int pt=n-1;
    while(unsure.size()){
        int id=unsure.top().second;
        while(vis[pt]) pt--;
        res[id]=pt;
        vis[pt]=true;
        unsure.pop();
    }
    vector<int> ans;
    for(int i=1;i<=n;i++)
        ans.push_back(res[i]);
    return ans;
}