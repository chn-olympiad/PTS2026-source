#include<bits/stdc++.h>
#include "perm.h"
// #define int long long
#define N 30000
using namespace std;
int C,T,L,R,a[N+5],tree[N*4+5],m;
vector<int>ans;
void init(int c,int t){
    C=c,T=t;
    return;
}
void pushup(int p){
    tree[p]=tree[p*2]+tree[p*2+1];
    return;
}
void modify(int l,int r,int x,int v,int p){
    if(l==r){
        tree[p]=v;
        return;
    }
    int mid=(l+r)>>1;
    if(x<=mid)modify(l,mid,x,v,p*2);
    if(mid<x)modify(mid+1,r,x,v,p*2+1);
    pushup(p);
    return;
}
int getsum(int s,int t,int l,int r,int p){
    if(s<=l&&r<=t)return tree[p];
    int mid=(l+r)>>1,sum=0;
    if(s<=mid)sum+=getsum(s,t,l,mid,p*2);
    if(mid<t)sum+=getsum(s,t,mid+1,r,p*2+1);
    return sum;
}
int getnext(int l,int r,int v,int p){
    if(tree[p]<=v)return -1;
    if(l==r)return l;
    int mid=(l+r)>>1;
    if(tree[p*2]>v)return getnext(l,mid,v,p*2);
    return getnext(mid+1,r,v-tree[p*2],p*2+1);
}
void build(int l,int r,int p){
    if(l==r){
        tree[p]=1;
        return;
    }
    int mid=(l+r)>>1;
    build(l,mid,p*2),build(mid+1,r,p*2+1);
    pushup(p);
    return;
}
int findl(int x){
    if(L<=1||query(0,R-1)-1<x)return -1;
    if((C==11||C==12)&&query(L-2,R-1)-1>=x)return L-1;
    int l=1,r=L-1,mid;
    while(l<r){
        int mid=(l+r+1)>>1;
        if(query(mid-1,R-1)-1>=x)l=mid;
        else r=mid-1;
    }
    return l;
}
int findr(int x){
    if(R>=m||query(L-1,m-1)-1<x)return -1;
    if((C==11||C==12)&&query(L-1,R)-1>=x)return R+1;
    int l=R+1,r=m,mid;
    while(l<r){
        int mid=(l+r)>>1;
        if(query(L-1,mid-1)-1>=x)r=mid;
        else l=mid+1;
    }
    return l;
}
vector<int>perm(int n){
    for(int i=1;i<=n;i++)a[i]=-1;
    int l=1,r=n,mid;
    m=n;
    while(l<r){
        mid=(l+r)>>1;
        if(query(0,mid-1)-1>=0)r=mid;
        else l=mid+1;
    }
    L=R=l,a[l]=0;
    build(1,n,1),modify(1,n,l,0,1);
    // if(C==11|||C==12){
    // }
    for(int i=1;i<n;i++){
        // cout<<"L="<<L<<" R="<<R<<" query="<<query(L-1,R-1)<<"\n";
        if(query(L-1,R-1)-1>=i){
            // cout<<"i="<<i<<" efwufdhewufuwe\n";
            int u=getnext(1,n,getsum(1,L,1,n,1),1);
            a[u]=i,modify(1,n,u,0,1);
        }
        else{
            int u=findl(i);
            if(u>0){
                modify(1,n,u,0,1);
                // cout<<"i="<<i<<" u="<<u<<"\n";
                a[u]=i,L=u;
            }
            else{
                u=findr(i);
                modify(1,n,u,0,1);
                a[u]=i,R=u;
            }
        }
        // cout<<"a:";
        // for(int i=1;i<=n;i++)cout<<a[i]<<" ";
        // cout<<"\n";
        // cout<<"tree:";
        // for(int i=1;i<=n;i++)cout<<getsum(i,i,1,n,1)<<" ";
        // cout<<"\n";
    }
    ans.clear();
    for(int i=1;i<=n;i++)ans.push_back(a[i]);//,cout<<"a["<<i<<"]="<<a[i]<<"\n";
    return ans;
}