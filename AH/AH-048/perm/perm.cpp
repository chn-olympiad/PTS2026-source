#include "perm.h"
#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(int)(b);i++)
#define per(i,a,b) for(int i=(a);i>=(int)(b);i--)
#define all(v) v.begin(),v.end()
#define mkp make_pair
#define fi first
#define se second
#define pb emplace_back
#define lb(x) ((x) & -(x))
#define ffs __builtin_ffsll
#define clz __builtin_clzll
#define ppcnt __builtin_popcountll
#define lg(x) (clz(1)-clz(x))
using namespace std;
void init(int c,int t)
{
    return;
}
std::vector<int> perm(int n)
{
    map<pair<int,int>,int> res;
    auto ask=[&](int l,int r)->int
    {
        if(l>r) swap(l,r);
        if(l<0||r>=n) return -1;
        if(res.count(mkp(l,r))) return res[mkp(l,r)];
        return res[mkp(l,r)]=query(l,r);
    };
    vector<int> ans(n,-1),val;
    int L=0,R=n-1,cur=n;
    int dell=-1,delr=-1;
    while(L<R)
    {
        int pos=L+1;
        if(dell==-1)
        {
            while(pos<=R&&ask(pos,R)==cur) pos++;
            rep(i,L,pos-2) ans[i]=val.back(),val.pop_back();
            L=pos-1;
            if(L==R) break;
            dell=ask(pos,R);
        }
        pos=R-1;
        if(delr==-1)
        {
            while(pos>=L&&ask(L,pos)==cur) pos--;
            rep(i,pos+2,R) ans[i]=val.back(),val.pop_back();
            R=pos+1;
            if(L==R) break;
            delr=ask(L,pos);
        }
        if(dell>delr)
        {
            ans[L]=dell,L++;
            while(cur-1>dell) val.pb(--cur);
            cur--;
            if(L==R) break;
            dell=-1;
        }
        else
        {
            ans[R]=delr,R--;
            while(cur-1>delr) val.pb(--cur);
            cur--;
            if(L==R) break;
            delr=-1;
        }
    }
    ans[L]=0;
    return ans;
}

