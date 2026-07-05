#include "perm.h"
#include<bits/stdc++.h>
#define reg register
#define mp make_pair
#define ll long long
#define pi pair<int,int>
#define il inline
#define db double
using namespace std;
const int N=3e4+5;
map<pi ,int>p;
int opt,sum[N*4],res[N],lef[N],rit[N];
bool vis[N];
void init(int c,int t){
    opt=c;
}
int read(int l,int r){
    int w=p[mp(l,r)];
    if(w>0)return w-1;
    w=query(l,r);
    p[mp(l,r)]=w+1;
    return w;
}
void build(int k,int l,int r){
    if(l==r){
        sum[k]=vis[l]^1;
        return;
    }
    int mid=(l+r)>>1;
    build(k*2,l,mid);
    build(k*2+1,mid+1,r);
    sum[k]=sum[k*2]+sum[k*2+1];
}
void modify(int k,int l,int r,int x){
    if(l==r){
        sum[k]=0;
        return;
    }
    int mid=(l+r)>>1;
    if(x<=mid)modify(k*2,l,mid,x);
    else modify(k*2+1,mid+1,r,x);
    sum[k]=sum[k*2]+sum[k*2+1];
}
int locate(int k,int l,int r,int x,int y){
    if(!sum[k])return -1;
    if(l==r){
        return l;
    }
    int mid=(l+r)>>1,res=-1;
    if(x<=mid)res=locate(k*2,l,mid,x,y);
    if(res==-1&&mid<y)res=locate(k*2+1,mid+1,r,x,y);
    return res;
}
std::vector<int> perm(int n){
    p.clear();
    for(reg int i=0;i<n;i++){
        vis[i]=res[i]=0;
        lef[i]=rit[i]=0;
    }
    int pos=0,l=1,r=n;
    while(l<=r){
        int mid=(l+r)>>1;
        int w=read(0,mid-1);
        if(w==0)l=mid+1;
        else r=mid-1,pos=mid;
    }
    p[mp(pos-1,pos-1)]=2;
    vis[pos-1]=1,res[pos-1]=0;
    int L=pos,R=pos;
    while(1){
        int x=read(L-1,R-1);
        if(x==n)break;
        int pos;
        if(read(0,R-1)>x){
            while(read(L-1,R-1)==x)L--;
            pos=L;
        }else{
            while(read(L-1,R-1)==x)R++;
            pos=R;
        }
        vis[pos-1]=1,res[pos-1]=x;
        int now=read(L-1,R-1);
        for(reg int i=x+1;i<now;i++)
            lef[i]=L,rit[i]=R;
    }
    build(1,0,n-1);
    for(reg int i=0;i<n;i++){
        if(!lef[i]&&!rit[i])continue;
        int pos=locate(1,0,n-1,lef[i]-1,rit[i]-1);
        res[pos]=i;
        modify(1,0,n-1,pos);
    }
    vector<int>ans;ans.clear();
    for(reg int i=0;i<n;i++)
        ans.push_back(res[i]);
    return ans;
}
