#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t){
    return;
}
vector<int>ans;
int pos[30005],s[120005];
map<pair<int,int>,int>qu;
int q(int l,int r){
    if(qu.find(make_pair(l,r))!=qu.end()){
        return qu[make_pair(l,r)];
    }
    return qu[make_pair(l,r)]=query(l,r);
}
void build(int l,int r,int x){
    if(l==r){
        s[x]=l;
        return;
    }
    s[x]=l;
    int mid=(l+r)/2;
    build(l,mid,x*2);
    build(mid+1,r,x*2+1);
}
int ask(int l,int r,int x,int L,int R){
    if(l>=L&&r<=R){
        return s[x];
    }
    if(l>R||r<L){
        return 0x3f3f3f3f;
    }
    int mid=(l+r)/2;
    return min(ask(l,mid,x*2,L,R),ask(mid+1,r,x*2+1,L,R));
}
void add(int l,int r,int x,int k){
    if(l==r){
        s[x]=0x3f3f3f3f;
        return;
    }
    int mid=(l+r)/2;
    if(k<=mid){
        add(l,mid,x*2,k);
    }else{
        add(mid+1,r,x*2+1,k);
    }
    s[x]=min(s[x*2],s[x*2+1]);
}
vector<int> perm(int n){
    memset(s,0,sizeof(s));
    build(0,n-1,1);
    qu.clear();
    memset(pos,0x3f,sizeof(pos));
    ans.clear();
    for(int i=1;i<=n;i++){
        ans.push_back(-1);
    }
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)/2;
        if(q(0,mid)!=0)r=mid;
        else l=mid+1;
    }
    ans[l]=0;
    pos[0]=l;
    add(0,n-1,1,l);
    int minn=l,maxn=l;
    for(int i=1;i<n;i++){
        if(q(minn,maxn)>i){
            int d=ask(0,n-1,1,minn,maxn);
            ans[d]=i;
            pos[i]=d;
        }else if(q(0,maxn)>i){
            l=0,r=minn-1;
            while(l<r){
                int mid=(l+r+1)/2;
                if(q(mid,maxn)>i)l=mid;
                else r=mid-1;
            }
            ans[l]=i;
            pos[i]=l;
            minn=l;
        }else{
            l=maxn+1,r=n-1;
            while(l<r){
                int mid=(l+r)/2;
                if(q(minn,mid)>i)r=mid;
                else l=mid+1;
            }
            ans[l]=i;
            pos[i]=l;
            maxn=l;
        }
        add(0,n-1,1,pos[i]);
    }
    return ans;
}
