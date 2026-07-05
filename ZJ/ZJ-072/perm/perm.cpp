#include "perm.h"
#include<bits/stdc++.h>
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define rep(k,l,r) for(int k=l;k<=r;++k)
#define per(k,r,l) for(int k=r;k>=l;--k)
using namespace std;
void init(int c, int t) {
    return;
}
const int N=3e4+5;
int pre[N],suf[N],l[N],r[N],fa[N];
bool used[N];
int find(int x) {
    if(fa[x]!=x)
        fa[x]=find(fa[x]);
    return fa[x];
}
vector<int> perm(int n) {
    rep(i,0,n-1)
        fa[i]=i,l[i]=0,r[i]=n-1,used[i]=false;
    vector<int> ans(n);
    int p=-1;
    per(i,n-1,0) {
        suf[i]=i==0? 0:query(0,i-1);
        if(suf[i]!=(i==n-1? n:suf[i+1])) {
            ans[i]=suf[i];
            used[ans[i]]=true;
            // debug("%d = %d\n",i,ans[i]);
            fa[i]=i+1;
            rep(j,suf[i],(i==n-1? n:suf[i+1])-1)
                r[j]=i;
        }
        if(!suf[i]) {
            p=i;
            break;      
        }
    }
    rep(i,0,p) {
        pre[i]=i==p? 0:query(i+1,n-1);
        if(pre[i]!=(i==0? n:pre[i-1])) {
            ans[i]=pre[i];
            used[ans[i]]=true;
            // debug("%d = %d\n",i,ans[i]);
            fa[i]=i+1;
            rep(j,pre[i],(i==0? n:pre[i-1])-1)
                l[j]=i;
        }
    }
    rep(i,0,n-1) {
        if(used[i])
            continue;
        // debug("%d : [%d,%d]\n",i,l[i],r[i]);
        int t=find(l[i]);
        assert(t<=r[i]);
        ans[t]=i;
        fa[t]=t+1;
    }
    // for(auto x:ans)
    //     debug("%d ",x);
    // debug("\n");
    return ans;
}
