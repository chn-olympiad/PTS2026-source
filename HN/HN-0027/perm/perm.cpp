#include "perm.h"
#include<bits/stdc++.h>

using namespace std;
const int N=3e4+5;
void init(int c,int t) {
    return ;
}
int pl[N],p[N];
int L[N],R[N];
int l[N],r[N];
struct node{
    int p,l,r;
}st[N];
int top;
vector<int> perm(int n){
    vector<int> a;
    for(int i=0;i<n;i++) a.push_back(0);
    for(int i=0;i<n;i++) L[i]=R[i]=0,pl[i]=-1;
    int k=0;
    R[n-1]=n;L[0]=n;
    for(int i=n-2;i>=0;i--) {
        R[i]=query(0,i);
        if(R[i]==0) {
            k=i;break;
        }
    }
    for(int i=1;i<=k+1;i++) L[i]=query(i,n-1);
    if(R[0]==1) pl[0]=0;
    for(int i=1;i<n;i++) {
        if(R[i]!=R[i-1]) pl[i]=R[i-1];
    }
    if(L[n-1]==1) pl[n-1]=0;
    for(int i=n-2;i>=0;i--) {
        if(L[i]!=L[i+1]) pl[i]=L[i+1];
    }
    for(int i=0;i<n;i++) l[i]=0,r[i]=n-1;
    for(int i=0;i<n;i++) {
        if(pl[i]!=-1) l[pl[i]]=i,r[pl[i]]=i;
    }
    int now=0;k=l[0];
    for(int i=k;i<n;i++) {
        while(now<R[i]&&now<n) r[now]=min(r[now],i),now++;
    }
    now=0;
    for(int i=k;i>=0;i--) {
        while(now<L[i]&&now<n) l[now]=max(l[now],i),now++;
    }
    top=0;
    for(int i=0;i<n;i++) {
        if(l[i]!=r[i]) {
            st[++top]=node{i,l[i],r[i]};
        }
        else pl[l[i]]=i;
    }
    sort(st+1,st+top+1,[](node x,node y){return x.r-x.l+1<y.r-y.l+1;});
    set<int> s;
    for(int i=0;i<n;i++) {
        if(pl[i]==-1) {
            s.insert(i);
        }
    }
    for(int i=1;i<=top;i++) {
        int x=st[i].p;
        int p=*s.lower_bound(st[i].l);
        pl[p]=x;s.erase(p);
    }
    for(int i=0;i<n;i++) a[i]=pl[i];
    // cerr<<"ok"<<"\n";
    return a;
}

/*
g++ .cpp -o 1. -std=c++14 -O2 

TeamA$2026SX_Day2*AC~
*/