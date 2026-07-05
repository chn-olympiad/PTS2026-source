#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
#define pb push_back
#define fi first
#define se second
#define vi vector<int>
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;
const int inf=0x3f3f3f3f,N=30005;
const ll INF=0x3f3f3f3f3f3f3f3f;
int C,n;
mt19937 sjh;
map<pair<int,int>,int> mp;
void init(int c,int t){
    C=c;
    sjh.seed(chrono::steady_clock().now().time_since_epoch().count());
}
int ask(int l,int r){
    if(l==0&&r==n-1) return n;
    if(l>r) return 0;
    if(mp.find({l,r})!=mp.end()) return mp[{l,r}];
    // assert(0<=l);
    // assert(l<=r);
    // assert(r<n);
    return mp[{l,r}]=query(l,r);
}
// int find0(int l,int r){
//     if(9<=C&&C<=10) return 0;
//     if(l==r) return l;
//     int mid=l+r>>1;
//     if(ask(0,mid)) return find0(l,mid);
//     return find0(mid+1,r);
// }
bitset<N> b,vis;
set<int> st;
int pl[N];
vi perm(int n){
    ::n=n;
    vis.reset(),mp.clear(),st.clear();
    for(int i=0;i<n;i++) st.insert(i);
    memset(pl,0x3f,sizeof pl);
    vector<int> ans(n,-1);
    int p0;
    for(int i=n-1;;i--){
        if(!ask(0,i))
        { p0=i+1; break; }
    }
    // debug("P = %d\n",p0);
    int l=p0,r=p0;
    auto setx=[&](int x,int w){
        // debug("! %d %d\n",x,w);
        ans[x]=w,pl[w]=x;
        st.erase(x);
    };
    setx(p0,0);
    int lst=ask(0,p0);
    for(int i=p0+1;i<n;i++){
        int w=ask(0,i);
        if(w!=lst) setx(i,lst);
        lst=w;
    }
    lst=ask(p0,n-1);
    for(int i=p0-1;~i;i--){
        int w=ask(i,n-1);
        if(w!=lst) setx(i,lst);
        lst=w;
    }
    for(int i=1;i<n;i++){
        if(pl[i]==inf)
            setx(*st.upper_bound(l),i);
        else if(pl[i]<l)
            l=pl[i];
        else if(pl[i]>r)
            r=pl[i];
    }
    // for(int x:ans) debug("%d ",x); debug("\n");
    return ans;
}