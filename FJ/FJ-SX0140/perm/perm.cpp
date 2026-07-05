#include "perm.h"
#include<bits/stdc++.h>
const int N=30010;
using namespace std;
int oo,t,k,q[N],ans[N],r[N];
void init(int x, int y) {
    oo=x,t=y;
    return;
}
vector<int> perm(int n) {
    vector<int> ans1(n);
    for(int i=0;i<=n;i++)
        q[i]=ans[i]=-1;
    k=0;
    q[n-1]=n;
    for(int i=n-2;i>=0;i--){
        q[i]=query(0,i);
        if(q[i]!=q[i+1])
            ans[i+1]=q[i];
        if(ans[i+1]==0){
            k=i+1;
            break;}
    }
    ans[k]=0;
    q[0]=n;
    for(int i=1;i<k;i++){
        q[i]=query(i,n-1);
        if(q[i]!=q[i-1])
            ans[i-1]=q[i];}
    for(int i=0;i<n;i++)
        r[i]=0;
    for(int i=0;i<n;i++)
        if(ans[i]!=-1)
            r[ans[i]]=1;
    int i=n-1,j1=n-1,y1=0,j2=0,y2=0;
    while(i>=0){
        while(r[i]&&i>=0)
            i--;
        if(i==-1)
            break;
        while(ans[j1]!=-1&&j1>k){
            y1=ans[j1];
            j1--;}
        while(ans[j2]!=-1&&j2<k){
            y2=ans[j2];
            j2++;}
        if((y1<y2||j1<=k)&&j2<k){
            ans[j2]=i;
            j2++;}
        else{
            ans[j1]=i;
            j1--;}
        i--;
    }
    for(int i=0;i<n;i++){
        ans1[i]=ans[i];
    }
    return ans1;
}
//g++ 1.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
/*
0 1
6
4 2 3 5 0 1*/