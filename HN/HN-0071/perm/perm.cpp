#include "perm.h"
#include <vector>
#include<bits/stdc++.h>
using namespace std;
int C,T;
const int MAXN=1e5+10;
void init(int c, int t){
    C=c,T=t;
}
struct node{
    int l,r,w;
}b[MAXN];
vector<int>ve;
int a[MAXN],vis[MAXN],mex,l,r,p,tot;
int g[MAXN];
void solver(int n){
    int lstr=r;int c=mex;
    while(r<n-1){
        r++;int w;
        if(l==0&&(~g[r])) w=g[r];
        else w=query(l,r);
        if(w!=mex){
            mex=w;a[r]=++p;break;
        }
    }int cnt=c+1;p=mex-1;
    for(int j=lstr+1;j<=min(r-1,lstr+mex-c-1);j++) a[j]=cnt++;
    int L=min(r,lstr+mex-c),R=r-1;
    if(L<=R){
        b[++tot]=(node){L,R,cnt};
    }
}
void solvel(int n){
    int lstl=l;int c=mex;
    while(l>0){
        l--;int w=query(l,r);
        if(w!=mex){
            mex=w;a[l]=++p;
            break;
        }
    }int cnt=c+1;p=mex-1;
    for(int j=lstl-1;j>=max(l+1,lstl-(mex-c)+1);j--) a[j]=cnt++;
    int L=l+1,R=max(l,lstl-(mex-c));
    if(L<=R) b[++tot]=(node){L,R,cnt};
}
int gt[MAXN],ones;
std::vector<int> perm(int n){
    l=0,r=n-1;int num=0;tot=0;ve.clear();
    for(int i=0;i<n;i++) a[i]=-1,vis[i]=0,g[i]=-1;
    while(l<=r){
        int mid=l+r>>1;g[mid]=query(0,mid);
        if(g[mid]!=0) num=mid,r=mid-1;
        else l=mid+1;
    }l=num,r=num;mex=1;a[num]=0;p=0;ones=0;
    for(int i=0;i<n;i++) if(~g[i]) gt[++ones]=i;
    while(1){
        if(l==0&&r==n-1) break;
        if(l==0) solver(n);
        else if(r==n-1) solvel(n);
        else{
            int w;
            int nxt=lower_bound(gt+1,gt+1+ones,r)-gt;
            if(~g[r]) w=g[r];
            else{
                if(nxt<=ones){
                    int nw=g[gt[nxt]];
                    if(nw==mex) w=mex;
                    else w=query(0,r);  
                }
                else{
                    w=query(0,r);
                }
            }g[r]=w;
            if(w!=mex) solvel(n);
            else solver(n);
        }
    }
    vector<int>v;int pos=0;vector<int>ans;
    for(int i=0;i<n;i++) if(~a[i]) vis[a[i]]=1;
    for(int i=0;i<n;i++) if(!vis[i]) v.push_back(i);
    sort(b+1,b+1+tot,[&](node x,node y){return x.w<y.w;});
    for(int i=1;i<=tot;i++){
        for(int j=b[i].l;j<=b[i].r;++j) a[j]=v[pos++];
    }
    for(int i=0;i<n;i++) ans.push_back(a[i]);
    return ans;
}
