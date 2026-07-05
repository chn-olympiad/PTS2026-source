#include<algorithm>
#include<iostream>
#include<cstring>
#include<vector>
#include<map>
#include "perm.h"
using namespace std;
typedef pair<int,int> pii;
const int MAXN=3e4+10;
map<pii,int> mp;
void init(int c, int t) {
    return;
}
int a[MAXN];
bool flag[MAXN];
#define lc (now<<1)
#define rc (now<<1|1)
struct Segment_Tree{
    struct Node{
        int l,r,maxl;
    }tr[MAXN<<2];
    void Build(int now,int l,int r){
        tr[now]={l,r,0};
        if(l==r){
            return;
        }
        int mid=l+r>>1;
        Build(lc,l,mid);
        Build(rc,mid+1,r);
    }
    void Upd(int now){
        tr[now].maxl=max(tr[lc].maxl,tr[rc].maxl);
    }
    void Update(int now,int x,int val){
        if(tr[now].l==tr[now].r){
            tr[now].maxl=max(tr[now].maxl,val);
            return;
        }
        int mid=tr[now].l+tr[now].r>>1;
        if(x<=mid){
            Update(lc,x,val);
        }
        else{
            Update(rc,x,val);
        }
        Upd(now);
    }
    int Query(int now,int l,int r){
        if(tr[now].l>=l&&tr[now].r<=r){
            return tr[now].maxl;
        }
        int mid=tr[now].l+tr[now].r>>1;
        if(r<=mid){
            return Query(lc,l,r);
        }
        else if(l>mid){
            return Query(rc,l,r);
        }
        else{
            return max(Query(lc,l,r),Query(rc,l,r));
        }
    }
}trl,trr;
int Get(int l,int r){
    pii tmp={l,r};
    if(mp.find(tmp)==mp.end()){
        mp[tmp]=query(l,r);
    }
    return mp[tmp];
}
int Findl(int n,int ql,int qr,int x){
    int l=ql,r=qr;
    while(l<r){
        int mid=l+r>>1;
        int val=trl.Query(1,0,mid);
        if(val<x){
            trl.Update(1,mid,Get(0,mid));
        }
        val=trl.Query(1,0,mid);
        if(val>=x){
            r=mid;
        }
        else{
            l=mid+1;
        }
    }
    return l;
}
int Findr(int n,int l,int r,int x){
    while(l<r){
        int mid=l+r+1>>1;
        int val=trr.Query(1,mid,n-1);
        if(val<x){
            trr.Update(1,mid,Get(mid,n-1));
        }
        val=trr.Query(1,mid,n-1);
        if(val>=x){
            l=mid;
        }
        else{
            r=mid-1;
        }
    }
    return l;
}
void Clear(){
    mp.clear();
    memset(flag,0,sizeof(flag));
    memset(a,0,sizeof(a));
}
std::vector<int> perm(int n) {
    Clear();
    vector<int> ret,pos;
    int val=1,l=0,r=n-1;
    trl.Build(1,0,n-1);
    trr.Build(1,0,n-1);
    l=r=Findl(n,0,n-1,val);
    flag[val]=1;
    a[l]=val;
    for(int i=0;i<n;i++){
        if(val==n+1){
            break;
        }
        else if(i<val){
            continue;
        }
        val++;
        int odl=l,odr=r;
        if(l>0&&Get(0,r)>=val){
            l=Findr(n,0,l-1,val);
            flag[val]=1;
            a[l]=val;
        }
        else{
            r=Findl(n,r+1,n-1,val);
            flag[val]=1;
            a[r]=val;
        }
        int lval=val;
        val=Get(l,r);
        if(l<odl){
            for(int j=l;j<odl;j++){
                if(!a[j]){
                    pos.push_back(j);
                }
            }
        }
        else{
            for(int j=odr+1;j<=r;j++){
                if(!a[j]){
                    pos.push_back(j);
                }
            }
        }
        for(int j=lval;j<=val;j++){
            if(!flag[j]&&pos.size()){
                int p=pos.back();
                pos.pop_back();
                a[p]=j;
                flag[j]=1;
            }
        }
    }
    for(int i=0;i<n;i++){
        ret.push_back(a[i]-1);
    }
    return ret;
}