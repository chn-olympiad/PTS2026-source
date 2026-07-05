#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

#define fileio(x,y) freopen(x,"r",stdin),freopen(y,"w",stdout)
#define tup tuple<int,int,int>
#define fir(x) (get<0>(x))
#define sec(x) (get<1>(x))
#define thr(x) (get<2>(x))
#define pii pair<int,int>
#define bit(x) bitset<x>
#define pb emplace_back
#define i12 __int128_t
#define mt make_tuple
#define mp make_pair
#define LL long long

const int   mod=998244353;
const int   maxn=3e4+10;

// query(L, R) -> mex(a[L, R])
// 100: n

void init(int c,int t)
{
    return (void)("Cellinia Texas.");
}

vector<int> perm(int n)
{
    vector<int> a(n,-1);
    bit(maxn) vis;
    // from left to zero
    int zero=-1,lst=n;
    for(int i=0; i<n-1; i++)
    {
        int res=query(i+1,n-1);
        if(res!=lst) lst=res,a[i]=res,vis.set(res);
        if(!res) { zero=i; vis.set(0); break; }
    }
    if(!~zero) zero=n-1,a[n-1]=0,vis.set(0); lst=n;
    // cerr<<zero<<'\n';
    for(int i=n-1; i>zero; i--)
    {
        int res=query(0,i-1);
        if(res!=lst) lst=res,a[i]=res,vis.set(res);
        if(!res) { zero=i; vis.set(0); break; }
    }
    int liml=n,limr=n,l=0,r=n-1;
    for(int i=n-1; ~i; i--)
    {
        if(vis[i]) continue;
        while(~a[l]) liml=a[l++];
        while(~a[r]) limr=a[r--];
        if(liml>limr)
        {
            if(i>liml) a[l]=i,l++;
            else if(i>limr) a[r]=i,r--;
            else cerr<<"ERROR "<<i<<' '<<l<<' '<<r<<' '<<liml<<' '<<limr<<'\n';
        }
        else
        {
            if(i>limr) a[r]=i,r--;
            else if(i>liml) a[l]=i,l++;
            else cerr<<"ERROR "<<i<<' '<<l<<' '<<r<<' '<<liml<<' '<<limr<<'\n';
        }
    }
    // reverse(a.begin(),a.end());
    return a;
}