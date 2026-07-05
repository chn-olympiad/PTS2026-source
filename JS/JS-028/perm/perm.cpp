#include "perm.h"
#include<bits/stdc++.h>
#ifdef LOCAL
#define debug(...) fprintf(stderr,__VA_ARGS__)
#else
#define debug(...) __VA_ARGS__
#endif
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
using namespace std;
const int N=30005;
int n;
void init(int c, int t) {
    return;
}
map<int,int> res[N];
int ask(int l,int r) {
    if(l>r) return 0;
    if(l==0&&r==n-1) return n;
    if(res[l].count(r)) return res[l][r];
    else return res[l][r]=query(l,r);
}
set<int> S;
vector<int> ans;
set<int>::iterator upd(int i,int x) {
    ans[i]=x;
    return S.erase(S.find(i));
}
vector<int> perm(int n) {
    ::n=n;
    ans.clear(),ans.resize(n);
    rep(i,0,n-1) S.insert(i);
    int p=n-1;
    while(ask(0,p-1)) p--;
    upd(p,0);
    int k=1,L=p,R=p;
    while(k<n) {
        if(ask(0,R)>k) {
            //k in [0,L-1]
            int l=0,r=L-1,q=-1;
            while(l<=r) {
                int mid=(l+r)>>1;
                if(ask(mid,n-1)>k) q=mid,l=mid+1;
                else r=mid-1;
            }
            assert(~q);
            upd(q,k);
            int mex=min(ask(0,R),ask(q,n-1));
            auto it=S.lower_bound(q);
            rep(i,k+1,mex-1) it=upd(*it,i);
            L=q,k=mex;
        }
        else {
            assert(ask(L,n-1)>k);
            int l=R+1,r=n-1,q=-1;
            while(l<=r) {
                int mid=(l+r)>>1;
                if(ask(0,mid)>k) q=mid,r=mid-1;
                else l=mid+1;
            }
            assert(~q);
            upd(q,k);
            int mex=min(ask(0,q),ask(L,n-1));
            auto it=S.lower_bound(L);
            rep(i,k+1,mex-1) it=upd(*it,i);
            R=q,k=mex;
        }
    }
    rep(i,0,n-1) res[i].clear();
    return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -Wall -fsanitize=address,undefined -DLOCAL
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
//for i in 1 2 3 4 5; do echo $i; ./perm < perm$i.in; done