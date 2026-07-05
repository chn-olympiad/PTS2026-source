#include<bits/stdc++.h>
#include "perm.h"
#define N 1000005
#define INF 1e9
using namespace std;
struct node{
    int l,r;
}e[N],d[N],f[N];
int a[N],fa[N],b[N],fl;
map<pair<int,int>,int>mp;
vector<int>ans;
int Find(int x){
    if(x==fa[x]) return x;
    return fa[x]=Find(fa[x]);
}
int Q(int l,int r){
    if(!mp[{l,r}]) mp[{l,r}]=query(l,r)+1;
    return mp[{l,r}]-1;
}
void init(int c,int t){
    if(c>=11&&c<=12) fl=1;
}
vector<int>solve(int n){
    int l=1,r=n,mx=n-1; ans.clear();
    while(l!=r){
        int x=query(l-1,r-2);
        if(x==mx) b[r]=mx,r--,mx--;
        else b[l]=mx,l++,mx--;
    }
    b[l]=0;
    for(int i=1;i<=n;i++) ans.push_back(b[i]);
    return ans;
}
vector<int>perm(int n){
    if(fl) return solve(n);
    int l=1,r=n,mid,k,op,lst=1,tmp; mp.clear(); mp[{0,n-1}]=n+1;
    for(int i=0;i<=n+1;i++) fa[i]=i,f[i]=e[i]=d[i]=node{0,0}; ans.clear();
    while(l<r){
        mid=l+r>>1;
        if(Q(l-1,mid-1)) r=mid;
        else l=mid+1;
    }
    e[1]=node{l,r};
    if(Q(0,l-1)!=1) op=0;
    else op=1;
    while(l!=1||r!=n){
        if(op){
            tmp=Q(l-1,n-1);
            while(true){
                k=Q(l-1,(++r)-1);
                if(k!=lst) e[k]=node{l,r},lst=k;
                f[k]=node{l,r};
                if(k==tmp) break;
            }
        }else{
            tmp=Q(0,r-1);
            while(true){
                k=Q((--l)-1,r-1);
                if(k!=lst) e[k]=node{l,r},lst=k;
                f[k]=node{l,r};
                if(k==tmp) break;
            }
        }
        op^=1;
    }
    for(int i=n;i;i--){
        if(!e[i].l){ d[i-1].l=d[i].l,d[i-1].r=d[i].r; continue; }
        d[i-1].l=e[i].l,d[i-1].r=e[i].r;
    }
    for(int i=0;i<n;i++){
        for(int j=Find(d[i].l);j<=d[i].r;j=Find(j+1)){
            if(f[i].l&&j>=f[i].l&&j<=f[i].r){ j=f[i].r; continue; }
            b[j]=i,fa[j]=j+1; break;
        }
    }
    for(int i=1;i<=n;i++) ans.push_back(b[i]);
    return ans;
}