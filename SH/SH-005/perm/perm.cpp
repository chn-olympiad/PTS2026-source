#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int pre[30010],suf[30010],p0,pl,pr,l,r,mid;
vector<int> em,ans;
void init(int c,int t) {}
inline int Q(int l,int r) {
    return query(l-1,r-1);
}
inline void S(int p,int x) {
    ans[p-1]=x;
}
vector<int> perm(int n) {
    em.clear();
    ans.resize(n);
    pre[n]=n;
    for (int i=n-1;;--i) if (!i||!(pre[i]=Q(1,i))) {
        p0=i+1;
        break;
    }
    suf[1]=n;
    for (int i=2;i<=p0;++i) suf[i]=Q(i,n);
    pl=pr=p0;
    S(p0,0);
    for (int i=1;i<n;++i) {
        if (pre[pr]>i&&suf[pl]>i) S(em.back(),i),em.pop_back();
        else if (suf[pl]<=i) {
            l=1;
            r=pl;
            while (r-l>1) {
                mid=l+r>>1;
                if (suf[mid]>i) l=mid;
                else r=mid;
            }
            for (int j=l+1;j<pl;++j) em.push_back(j);
            S(pl=l,i);
        }
        else {
            l=pr;
            r=n;
            while (r-l>1) {
                mid=l+r>>1;
                if (pre[mid]>i) r=mid;
                else l=mid;
            }
            for (int j=pr+1;j<r;++j) em.push_back(j);
            S(pr=r,i);
        }
    }
    return ans;
}