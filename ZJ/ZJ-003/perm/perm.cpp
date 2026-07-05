#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c,int t) {
}

int ask(int l,int r) {
    if(l>r) return 0;
    return query(l,r);
}

vector<int> perm(int n) {
    vector<int> res(n,-1);
    int lst=n;
    int p0=-1;
    for(int i=1;i<=n;i++) {
        int val=ask(i,n-1);
        if(val!=lst) {
            res[i-1]=val;
            lst=val;
            if(val==0) {
                p0=i-1;
                for(int j=i-1;j<n-1;j++) {
                    val=ask(0,j);
                    if(val!=lst) {
                        res[j]=lst;
                        lst=val;
                    }
                }
                res[n-1]=lst;
                break;
            }
        }
    }
    assert(p0!=-1);
    vector<int> pre(n+1,n),suf(n+1,n);
    for(int i=0;i<n;i++) {
        if(res[i]!=-1) pre[i+1]=min(pre[i],res[i]);
        else pre[i+1]=pre[i];
    }
    for(int i=n;i>=1;i--) {
        if(res[i-1]!=-1) suf[i-1]=min(suf[i],res[i-1]);
        else suf[i-1]=suf[i];
    }
    vector<bool> vis(n,0);
    for(int i=0;i<n;i++) if(res[i]!=-1) vis[res[i]]=1;
    int pl=p0,pr=p0;
    for(int i=0;i<n;i++) if(!vis[i]) {
        while(pl>=0 && res[pl]!=-1) pl--;
        while(pr<n && res[pr]!=-1) pr++;
        if(pre[pl+1]<suf[pr]) res[pl--]=i;
        else res[pr++]=i;
    }
    return res;
}
//8:50