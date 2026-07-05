#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
constexpr int N=1e5+5;
struct SegmentTree{
    int minn[N<<5],ls[N<<5],rs[N<<5],cnt;
    void clear(){cnt=0;}
    void pushup(int p){minn[p]=min(minn[ls[p]],minn[rs[p]]);}
    void build(int&p,int pl,int pr){
        minn[p=++cnt]=-1;
        if(pl==pr)return;
        const int mid=(pl+pr)>>1;
        build(ls[p],pl,mid),build(rs[p],mid+1,pr);
    }
    void update(int pre,int&p,int x,int v,int pl,int pr){
        p=++cnt;
        if(pl==pr){minn[p]=v;return;}
        const int mid=(pl+pr)>>1;
        if(mid>=x)rs[p]=rs[pre],update(ls[pre],ls[p],x,v,pl,mid);
        else ls[p]=ls[pre],update(rs[pre],rs[p],x,v,mid+1,pr);
        pushup(p);
    }
    int query(int p,int x,int pl,int pr){
        // cout<<"query "<<p<<' '<<x<<' '<<pl<<' '<<pr<<' '<<minn[p]<<'\n';
        if(pl==pr)return pl;
        const int mid=(pl+pr)>>1;
        if(minn[ls[p]]<x)return query(ls[p],x,pl,mid);
        else return query(rs[p],x,mid+1,pr);
    }
}tr;
int n,rt[N];
int query(int l,int r){return tr.query(rt[r+1],l,0,n);}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int c,t;cin>>c>>t;
    init(c,t);
    while(t--){
        cin>>n;
        vector<int>a(n),p(n),ans;
        for(int i=0;i<n;i++)cin>>a[i],p[a[i]]=i;
        tr.clear(),tr.build(rt[0],0,n);
        for(int i=0;i<n;i++)tr.update(rt[i],rt[i+1],a[i],i,0,n);
        ans=perm(n);
        
    }
    return 0;
}