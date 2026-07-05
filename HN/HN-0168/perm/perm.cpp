#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int C,T;
int a[N],fa[N];
map<int,map<int,int>>t;
vector<int>ans;
void init(int c, int t){
    C=c,T=t;
    return;
}
int qr(int l,int r){
    if(!t[l].count(r))return t[l][r]=query(l,r);
    return t[l][r];
}
int get(int l,int r){
    if(l==r)return l;
    int mid=(l+r)>>1;
    if(qr(l,mid)>=1)return get(l,mid);
    else return get(mid+1,r);
}
int find(int x){
    return fa[x]==x?x:fa[x]=find(fa[x]);
}
vector<int> Ano_perm(int l,int n);
vector<int> perm(int n){
    memset(a,-1,sizeof a);
    for(auto i:t)i.second.clear();
    t.clear();
    ans.clear();
    int l,r;
    if(C==9||C==10)l=r=0;
    else if(qr(n-1,n-1)==1)l=r=n-1;
    else l=r=get(0,n-1);
    a[l]=0;

    if(C==11||C==12)return Ano_perm(l,n);

    for(int i=0;i<=n+1;i++)fa[i]=i;
    fa[l]=l+1;
    for(int i=1;i<n-1;i++){
        if(qr(l,r)>=i+1){
            a[find(l)]=i,fa[find(l)]=find(find(l)+1);
            continue;
        }
        if(qr(0,r)>=i+1){
            int ll=0,rr=r,s=0;
            while(ll+1<rr){
                int mid=(ll+rr)>>1;
                s=qr(mid,r);
                if(s>=i+1)ll=mid;
                else rr=mid;
            }
            a[ll]=i,fa[find(ll)]=find(find(ll)+1);
            l=min(l,ll);
        }
        else{
            int ll=r,rr=n-1;
            while(ll+1<rr){
                int mid=(ll+rr)>>1;
                if(qr(l,mid)>=i+1)rr=mid;
                else ll=mid;
            }
            a[rr]=i,fa[find(rr)]=find(find(rr)+1);
            r=max(r,rr);
        }
    }
    for(int i=0;i<n;i++)ans.push_back(a[i]==-1?n-1:a[i]);
    return ans;
}
vector<int> Ano_perm(int l,int n){
    int r=l,now=0;
    while(l>0){
        now++;
        if(qr(l-1,r)>=now+1)a[--l]=now;
        else a[++r]=now;
        if(r==n-1||l==0)break;
    }
    if(l==0)while(r<n-1)a[++r]=++now;
    if(r==n-1)while(l>0)a[--l]=++now;
    for(int i=0;i<n;i++)ans.push_back(a[i]);
    return ans;
}