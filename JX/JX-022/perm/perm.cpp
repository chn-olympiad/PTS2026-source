#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int vv[N],a[N],now;
//map<int,int> vis[N];
void init(int c, int t) {
    return;
}
int ask(int l,int r){
    int res=query(l,r);
    return res;
}
void solvel(int l,int r,int lim);
void solver(int l,int r,int lim);
void solvel(int l,int r,int lim){
    if(l>=r)return;
    int t=ask(l,r-1);
    if(t<lim){
        a[r]=t;vv[t]=1;
        if(t<a[l])solver(l+1,r,a[l]);
        else solvel(l,r-1,t);
    }
    else{
        while(vv[now])now--;
        a[r]=now;vv[now]=1;
        solvel(l,r-1,lim);
    }
}
void solver(int l,int r,int lim){
    //cout<<"R:"<<l<<" "<<r<<" "<<lim<<endl;
    if(l>=r)return;
    int t=ask(l+1,r);
    if(t<lim){
        a[l]=t;vv[t]=1;
        if(t<a[r])solvel(l,r-1,a[r]);
        else solver(l+1,r,t);
    }
    else{
        while(vv[now])now--;
        vv[now]=1;a[l]=now;
        solver(l+1,r,lim);
    }
}
int c[N];
std::vector<int> perm(int n) {
    int A=ask(1,n-1),B=ask(0,n-2);
    for(int i=0;i<n;i++)vv[i]=0;
    vv[A]=vv[B]=1;now=n-1;
    a[0]=A,a[n-1]=B;
    if(A<B)solvel(0,n-2,B);
    else solver(1,n-1,A);
    vector<int> res;
    for(int i=0;i<n;i++)
    res.push_back(a[i]);
    return res;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static