#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int,int>;
using pll = pair<ll,ll>;

#define popc __builtin_popcount
#define eb emplace_back
#define ep emplace
#define mp make_pair
#define fi first
#define se second
#define all(x) x.begin(),x.end()
#define ffor(i,l,r) for(int i=(l),_=(r);i<=_;i++)
#define rfor(i,r,l) for(int i=(r),_=(l);i>=_;i--)

random_device rd;
mt19937 rng(rd());

typedef array<int,3> ar3;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    int l=0,r=n-1,cur;
    vector<int>p(n,-1),vis(n,0),mark(n,0);
    cur=n;
    while(1){
        int ret = query(l+1,n-1);
        if(ret==cur)p[l]=cur;
        else p[l]=ret,vis[ret]=1,mark[l]=1;
        if(ret==0)break;
        cur=ret,l++;
    }
    cur=n;
    while(l<r){
        int ret=query(0,r-1);
        if(ret==cur)p[r]=cur;
        else p[r]=ret,vis[ret]=1,mark[r]=1;
        cur=ret,r--;
    }
    vector<int>vp,vn;
    ffor(i,0,n-1)if(!vis[i])vn.eb(i);
    ffor(i,0,n-1)if(!mark[i])vp.eb(i);
    sort(all(vn),greater<int>());
    sort(all(vp),[&](int x,int y){return p[x]>p[y];});
    int len=vp.size();
    ffor(i,0,len-1)p[vp[i]]=vn[i];
    return p;
}
