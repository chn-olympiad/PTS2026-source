#include<bits/stdc++.h>
using namespace std;
#include "perm.h"


void init(int c, int t) {
    return;
} 
#define vi vector<int>
#define pii pair<int,int>
#define ull unsigned long long
#define rep(x,y,z) for(int x=(y);x<=(z);x++)
#define per(x,y,z) for(int x=(y);x>=(z);x--)
#define eb emplace_back
#define pob pop_back
#define debug(x) (cerr<<"line("<<__LINE__<<") "<<#x<<": "<<(x)<<"\n")
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
/*
ez
lv ti ba
*/
map<pair<int,int>,int> mp;    
#define ask HaChiMiNanMeLuDo
int ask(int l,int r){
    // assert(l<=r);
    if(mp.count({l,r})) return mp[{l,r}];
    int x=query(l-1,r-1);
    mp[{l,r}]=x;
    return x;
}
std::vector<int> perm(int n) {
    // assert(0);
    vi p(n+1);
    mp.clear();
    mp[{1,n}]=n;
    int posl=0;
    int posr=0;
    {
        int l=1;
        int r=n-1;
        for(;ask(l,r)>1;){
            r--;
        }
        posr=r+1;
        if(ask(l,r)==1){ 
            p[r+1]=1;
        }else{
            // assert(ask(l,r)==0);
            p[r+1]=0;
        }
    }
    {
        int l=2;
        int r=n;
        for(;ask(l,r)>1;){
            l++;
        }
        posl=l-1;
        p[l-1]=p[posr]^1;
    }
    vi nl;
    int l=posl;
    int r=posr;
    int nowmx=min<int>(ask(1,r),ask(l,n));
    int premx=2;
    rep(i,posl+1,posr-1){
        nl.eb(i);
    }
    // debug(posl);
    // debug(posr);
    for(;premx<nowmx;){
        // assert(nl.size());
        p[nl.back()]=premx;
        premx++;
        nl.pop_back();
    }
    // return 0;
    for(;nowmx!=n;){
        // assert(nowmx==min<int>(ask(1,r),ask(l,n)));
        if(ask(1,r)>nowmx){
            // assert(ask(l,n)==nowmx);
            for(;ask(l,n)==nowmx;){
                l--;
                nl.eb(l);
            }
            premx=nowmx;
            // debug(l);
            // debug(r);
            nowmx=min<int>(ask(l,n),ask(1,r));
            nl.pop_back();
            p[l]=premx; 
            premx++;
            // debug(l);
            // debug(r);
            // debug(nowmx);
            for(;premx<nowmx;){
                // assert(nl.size());
                p[nl.back()]=premx;
                premx++;
                nl.pop_back();
            }
        }else{
            // assert(ask(1,r)==nowmx);
            for(;ask(1,r)==nowmx;){
                r++;
                nl.eb(r);
            }
            premx=nowmx;
            // debug(l);
            // debug(r);
            nowmx=min<int>(ask(1,r),ask(l,n));
            nl.pop_back();
            p[r]=premx;
            premx++;
            for(;premx<nowmx;){
                // assert(nl.size());
                p[nl.back()]=premx;
                premx++;
                nl.pop_back();
            }
        }
    }
    // assert(l==1&&r==n&&nl.empty());
    p.erase(begin(p));
    return p;
}
/*

*/
