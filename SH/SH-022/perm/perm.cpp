#include "perm.h"
#include<bits/stdc++.h>
#define N 30001
using namespace std;
typedef long long ll;
ll pmn[N],smn[N],a[N],id[N],len;
struct Range{
    ll l,r,len,id;
    bool operator<(const Range&now)const{
        return len<now.len||len==now.len&&l<now.l;
    }
} ra[N];
vector<int> vec;
ll find(ll x){
    if(id[x]==x) return x;
    return (id[x]=find(id[x]));
}
void init(int c, int t) {
    for(ll i=1;i<=len;i++) pmn[i]=smn[i]=a[i]=id[i]=0;
    len=0; vec.clear();
    return;
}
std::vector<int> perm(int n) {
    ll p0=n;
    for(ll i=1;i<=n;i++) pmn[i]=smn[i]=a[i]=id[i]=0;
    len=0; vec.clear();
    for(ll i=1;i<n;i++){
        pmn[i]=query(i,n-1);
        if(!pmn[i]){
            p0=i;
            break;
        }
    }
    for(ll i=n;i>p0;i--) smn[i]=query(0,i-2);
    ll vn=n-1;
    for(ll i=1;i<=p0;i++){
        while(vn>pmn[i]){
            ra[vn]=(Range){i-1,n-1};
            vn--;
        }
        if(vn==pmn[i]){
            ra[vn]=(Range){i-1,i-1};
            vn--;
        }
    }
    vn=n-1;
    for(ll i=n;i>=p0;i--){
        while(vn>smn[i]){
            ll l=0,r=i-1;
            if(l>ra[vn].l) ra[vn].l=l;
            if(r<ra[vn].r) ra[vn].r=r;
            vn--;
        }
        if(vn==smn[i]){
            ll l=i-1,r=i-1;
            if(l>ra[vn].l) ra[vn].l=l;
            if(r<ra[vn].r) ra[vn].r=r;
            vn--;
        }
    }
    for(ll i=0;i<n;i++) ra[i].len=ra[i].r-ra[i].l+1,ra[i].id=i;
    sort(ra,ra+n);
    for(ll i=0;i<n;i++) id[i]=i;
    for(ll i=0;i<n;i++){
        ll l=find(ra[i].l);
        a[l]=ra[i].id;
        id[l]=l+1;
    }
    for(ll i=0;i<n;i++) vec.push_back(a[i]);
    return vec;
}
