#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
constexpr int N=5e2+2;
int n,m,k,p;
bool a[N][N];
void init(int c,int t){}
void work(pair<int,int>x,pair<int,int>y){
    if(x.first==y.first)swap(x.first,x.second),swap(y.first,y.second);
    vector<int>r1,r2;
    r1.push_back(x.second),r1.push_back(x.first);
    for(int i=1;r1.size()<k-1&&i<=n;i++)
        if(i!=x.first&&i!=x.second&&i!=y.first&&i!=y.second)r1.push_back(i);
    invert(r1);
    r2.resize(k);
    for(int i=1;i<r1.size();i++)r2[i-1]=r1[i];
    r2[k-1]=y.second;
    invert(r2);
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    ::n=n,::m=m,::k=k,::p=p;
    memset(a,0,sizeof(a));
    for(int i=0;i<m;i++)a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    vector<pair<int,int>>res;
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(!a[i][j])res.push_back({i,j});
        for(pair<int,int>x:res)invert({x.first,x.second});
    }else if(k%4==0||k%4==1){
        report(n*(n-1)/2-((n*(n-1)/2&1)!=(m&1)));
    }else{
        report(n*(n-1)/2);
    }
}