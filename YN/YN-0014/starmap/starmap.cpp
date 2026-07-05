#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int a[N],p[N],sum[N],id[N],n,len,start[N],siz;
struct node{
    int l,r,t;
}qq[N],qr[N];
void insrt(int x){
    p[id[x]]++;
    sum[x]++;
}
void del(int x){
    p[id[x]]--;
    sum[x]--;
}
int rnk(int x){
    int rk=1;
    for(int i=1;i<id[x];i++)rk+=p[i];
    for(int i=start[id[x]];i<x;i++)rk+=sum[i];
    return rk;
}
int kth(int x){
    int i,now=0;
    for(i=1;now+p[i]<=x;i++)now+=p[i];
    for(i=start[id[i]];now+sum[i]<=x;i++)now+=sum[i];
    return i;
}
int pre(int x){
    return kth(rnk(x)-1);
}
int nxt(int x){
    return kth(rnk(x+1));
}
bool cmp(node a,node b){
    if(a.l/siz==b.l/siz)return a.r==b.r?a.t<b.t:a.r<b.r;
    return a.l<b.l;
}
void add(int x){
    insrt(x);
}
void sub(int x){
    del(x);
}
void change(int x,int t){
    if(qq[x].l<=qr[t].l&&qr[t].l<=qq[x].r){
        sub(a[qr[t].l]);
        add(qr[t].r);
    }
    swap(a[qr[t].l],qr[t].r);
}
void init(int c,int t){
    return;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    report(n*(n-1)/2);
}
