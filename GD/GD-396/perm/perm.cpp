#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
struct L{int l,r,x;}a[N],b[N];
struct F{int l,r,x,f;};
vector<F>tmp;
int tr[N];
void upd(int k,int n){while(k<=n)++tr[k],k+=k&-k;}
int qry(int k){int t=0;while(k)t+=tr[k],k-=k&-k;return t;}
int qry(int l,int r){return qry(r+1)-qry(l);}
void add(int l,int r,int x){tmp.push_back({l,r,x,r-l+1-qry(l,r)});}
bool cmp(F x,F y){return x.f<y.f;}
void init(int c,int t){}
vector<int>perm(int n){
    int la=0,lb=0,id=0;
    vector<int>ans(n,-1),vis(n,0);
    a[0]=b[0]={0,n-1,n+1};tmp.clear();
    for(int i=1;i<=n;i++) tr[i]=0;
    for(int i=1;i<n;i++){
        // cout<<i<<' '<<n-1<<'\n';
        // int x;cin>>x;
        id=i;
        int x=query(i,n-1);
        if(!vis[x]) ans[i-1]=x,vis[x]=1,a[++la]={i,n-1,x},upd(i,n);
        if(!x) break;
    }
    // cout<<id<<'\n';
    for(int i=n-2;i>=0&&i>=id-1;i--){
        // cout<<0<<' '<<i<<'\n';
        // int x;cin>>x;
        int x=query(0,i);
        if(!vis[x]) ans[i+1]=x,vis[x]=1,b[++lb]={0,i,x},upd(i+2,n);
        if(!x) break;
    }
    for(int i=0;i<n;i++) if(!vis[i]){
        int l,r,mid,ia,ib;
        l=1,r=la,ia=0;
        while(l<=r) mid=l+r>>1,a[mid].x>i?ia=mid,l=mid+1:r=mid-1;
        l=1,r=lb,ib=0;
        while(l<=r) mid=l+r>>1,b[mid].x>i?ib=mid,l=mid+1:r=mid-1;
        if(b[ib].l<=a[ia].l&&a[ia].r<=b[ib].r) add(a[ia].l,a[ia].r,i);
        else if(a[ia].l<=b[ib].l&&b[ib].r<=a[ia].r) add(b[ib].l,b[ib].r,i);
        else if(a[ia].r>=b[ib].l&&a[ia].l<=b[ib].l) add(b[ib].l,a[ia].r,i);
        else if(a[ia].l<=b[ib].r&&b[ib].l<=a[ia].l) add(a[ia].l,b[ib].r,i);
    }
    sort(tmp.begin(),tmp.end(),cmp);
    for(auto[l,r,x,f]:tmp){
        // cout<<f<<' ';
        for(int i=l;i<=r;i++) if(ans[i]<0){ans[i]=x,vis[x]=1;break;}
    }
    vector<int>tt;
    for(int i=0;i<n;i++) if(!vis[i]) tt.push_back(i);
    for(int i=0;i<n;i++) if(ans[i]<0) ans[i]=tt.back(),tt.pop_back();
    return ans;
}