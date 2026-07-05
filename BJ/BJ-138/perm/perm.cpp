#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
void init(int c,int t){
    return;
}
struct num{
    int l,r,x;
}v[N];
bool cmp(num x,num y){
    return (x.r-x.l+1)<(y.r-y.l+1);
}
int pre[N],suf[N],s[4*N];
void build(int p,int l,int r){
    s[p]=0;
    if(l==r) return;
    int mid=(l+r)/2;
    build(2*p,l,mid); build(2*p+1,mid+1,r);
}
void update(int p,int l,int r,int x){
    if(l==r){
        s[p]++;
        return;
    }
    int mid=(l+r)/2;
    if(x<=mid) update(2*p,l,mid,x);
    else update(2*p+1,mid+1,r,x);
    s[p]=s[2*p]+s[2*p+1];
}
int query1(int p,int l,int r,int L,int R){
    if(L>R) return 0;
    if(L<=l&&r<=R) return s[p];
    int mid=(l+r)/2,sum=0;
    if(L<=mid) sum+=query1(2*p,l,mid,L,R);
    if(R>mid) sum+=query1(2*p+1,mid+1,r,L,R);
    return sum;
}
int query2(int p,int l,int r,int L,int R,int x,int y){
    if(l==r) return l;
    int mid=(l+r)/2;
    if(R<=mid) return query2(2*p,l,mid,L,R,x,y);
    if(L>mid) return query2(2*p+1,mid+1,r,L,R,x,y+s[2*p]);
    if(y+s[2*p]==x+mid-L+1) return query2(2*p+1,mid+1,r,mid+1,R,x+mid-L+1,y+s[2*p]);
    return query2(2*p,l,mid,L,mid,x,y);
}
vector<int> perm(int n){
    vector<int> ans;
    pre[n-1]=n;
    int pt=n-1;
    for(int i=n-2;i>=0;i--){
        pre[i]=query(0,i);
        if(!pre[i]){
            for(int j=0;j<i;j++) pre[j]=0;
            break;
        }
        pt--;
    }
    suf[0]=n;
    for(int i=1;i<=pt;i++) suf[i]=query(i,n-1);
    for(int i=pt+1;i<n;i++) suf[i]=0;
    for(int i=0;i<n;i++){
        v[i]=(num){0,n-1,i};
        ans.push_back(-1);
    }
    int y=0;
    for(int i=0;i<n;i++){
        for(int j=y;j<pre[i];j++) v[j].r=min(v[j].r,i);
        if(pre[i]!=n) v[pre[i]].l=max(v[pre[i]].l,i+1);
        y=pre[i];
    }
    y=0;
    for(int i=n-1;i>=0;i--){
        for(int j=y;j<suf[i];j++) v[j].l=max(v[j].l,i);
        if(suf[i]!=n) v[suf[i]].r=min(v[suf[i]].r,i-1);
        y=suf[i];
    }
    sort(v,v+n,cmp);
    build(1,0,n-1);
    for(int i=0;i<n;i++){
        int sum=query1(1,0,n-1,0,v[i].l-1);
        int pos=query2(1,0,n-1,v[i].l,v[i].r,sum,0);
        update(1,0,n-1,pos);
        ans[pos]=v[i].x;
    }
    return ans;
}