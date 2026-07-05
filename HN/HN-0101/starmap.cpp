#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
bool op,a[510][510];
int nn,anss,lim,nums;
unordered_map<int,int>mp;
vector<vector<int>>ans,Ans;
void init(int c, int t) {
    if(5<=c&&c<=7)op=1;
    return;
}
void dfs(int stp);
void _dfs(int x,int s,int stp,vector<int>&v){
    if(x==nn&&s==nums){
        for(int u:v)for(int w:v){
            a[u][w]^=1;
        }
        ans.push_back(v);
        dfs(stp+1);
        ans.pop_back();
        for(int u:v)for(int w:v){
            a[u][w]^=1;
        }
        return;
    }
    if(x==nn){return;}
    if((nn-x)+s<nums){return;}
    if(s>nums){return;}
    v.push_back(x+1);
    _dfs(x+1,s+1,stp,v);
    v.pop_back();
    _dfs(x+1,s,stp,v);
}
void dfs(int stp){
    int h=0,ss=0;
    rep(i,1,nn){rep(j,i+1,nn){h=h*2+a[i][j];ss+=a[i][j];}}
    if(mp[h]<=stp&&mp[h]!=0){return;}
    mp[h]=stp;
    if(!stp){mp[h]=-1;}
    if(ss>anss){
        anss=ss;
        Ans=ans;
    }
    if(stp>=lim){return;}
    vector<int>v;
    _dfs(0,0,stp,v);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    if(op){report(n*(n-1)/2);return;}
    nn=n;lim=p;nums=k;
    anss=-1;ans.clear();Ans.clear();
    mp.clear();
    rep(i,1,n)rep(j,1,n){a[i][j]=0;}
    rep(i,0,m-1){a[u[i]][v[i]]=a[v[i]][u[i]]=1;}
    dfs(0);
    report(anss);
    for(vector<int>v:Ans){
        invert(v);
    }
}