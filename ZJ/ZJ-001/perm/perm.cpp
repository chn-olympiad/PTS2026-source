#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define ll int
const ll inf = 1e9;
#define Max(x,y) x = max(x,y)
#define Min(x,y) x = min(x,y)
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
void init(int c, int t) {
    return;
}
const ll N = 30005;
ll nn,lsq,a[N];
bool us[N];
map<ll,ll> mp[N];
ll qry(ll l,ll r){
    if (mp[l].count(r)) return lsq = mp[l][r];
    lsq = mp[l][r] = query(l,r);
    // printf("[%d,%d] : %d\n",l,r,mp[l][r]);
    return lsq;
}
void work_fill(){
    ll l = 0, r = nn-1, v = nn-1;
    while (1){
        while (v>=0 && us[v]) v--;
        if (v<0) break;
        while (a[l]!=-1) l++;
        while (a[r]!=-1) r--;
        if (a[l-1]>a[r+1]) a[l] = v;
        else a[r] = v;
        us[v] = true;
    }
}
std::vector<int> perm(int n) {
    ll i,j;
    nn = n;
    fr(i,0,n) us[i] = false, a[i] = -1, mp[i].clear();
    ll l = 0, r = n-1, vl = qry(l+1,r), vr = qry(l,r-1);
    while (l<r){
        // printf("l = %lld , r = %lld , vl = %lld , vr = %lld\n",l,r,vl,vr);
        if (vl>vr){//del left
            a[l] = vl;
            us[vl] = true;
            l++;
            ll ls = vl;//qry(l,r);
            while (l<r && qry(l+1,r)==ls) l++;
            vl = lsq;
            continue;
        }
        else {
            a[r] = vr;
            us[vr] = true;
            r--;
            ll ls = vr;//qry(l,r);
            while (l<r && qry(l,r-1)==ls) r--;
            vr = lsq;
            continue;
        }
    }
    us[0] = true, a[l] = 0;
    // fr(i,0,n-1) printf("%d ",a[i]); putchar('\n');
    work_fill();
    vector<ll> ans;
    fr(i,0,n-1) ans.push_back(a[i]);
    return ans;
}
//g++ grader.cpp perm.cpp -o a -std=gnu++14 -O2 -static