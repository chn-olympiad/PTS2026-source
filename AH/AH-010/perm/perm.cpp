#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int C;
void init(int c, int t) {
    C=c;
    return ;
}

namespace qwqwq {
    const int N=6e4+5;
    int ans[N];
    set<int> st;
    int nn;

    const ll b=1e5;
    unordered_map<ll,int> mp;
    int qry(int l,int r) {
        if(l<0 || r>=nn) return 1e9;
        if(mp.count(b*l+r)) return mp[b*l+r];
        return mp[b*l+r]=query(l,r);
    }

    vector<int> solve(int n) {
        mp.clear(); nn=n;
        memset(ans,-1,sizeof ans);
        vector<int> ret(n);
        int l=0,r=n-1,mid,res;
        if(C==9 || C==10) res=0;
        else {
            for(;l<=r;) {
                mid=(l+r)>>1;
                if(qry(0,mid)) res=mid,r=mid-1;
                else l=mid+1;
            }
        }
        int L,R,nw=1; ans[0]=res; L=R=res;
        if(C==11 || C==12) {
            for(int i=1;i<n;++i) {
                if(qry(L-1,R)==i) ans[i]=R+1,++R;
                else ans[i]=L-1,--L;
            }
        }
        else {
            nw=1; bool tg=false;
            for(;L>0 || R<n-1;tg=true) {
                if(tg) nw=qry(L,R);
                if(R==n-1 || (L>0 && qry(L,n-1)==nw)) {
                    for(int i=L-1;;--i) {
                        if(qry(i,R)!=nw) { ans[nw]=i; L=i; break; }
                    }
                }
                else {
                    for(int i=R+1;;++i) {
                        if(qry(L,i)!=nw) { ans[nw]=i; R=i; break; }
                    }
                }
            }
        }
        L=n,R=0;
        for(int i=0;i<n;++i) st.insert(i);
        for(int i=0;i<n;++i) {
            if(~ans[i]) ret[ans[i]]=i,L=min(ans[i],L),R=max(ans[i],R),st.erase(ans[i]);
            else {
                auto it=st.lower_bound(L);
                ret[*it]=i; st.erase(it);
            }
        }
        return ret;
    }
};

vector<int> perm(int n) { return qwqwq::solve(n); }
