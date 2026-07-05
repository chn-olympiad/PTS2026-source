#include "perm.h"
#include <bits/stdc++.h>
void init(int c, int t) {
    return;
}
int a[30009],b[30009],vq[30009],p[30009];
struct n_t{
    int a,b;
} aa[30009];
bool cmp(n_t x,n_t y) {
    return x.a<y.a;
}
std::vector<int> perm(int n) {
    memset(a,0,sizeof(a));
    memset(b,0,sizeof(b));
    memset(vq,0,sizeof(vq));
    for(int i=0;i+1<n;i++) {
        a[i]=query(i+1,n-1);
        if(a[i]==0) {
            break;
        }
    }
    for(int i=n-1;i>=1;i--) {
        if(a[i-1]!=0) break;
        b[i]=query(0,i-1);
    }
    memset(p,-1,sizeof(p));
    p[0]=a[0];p[n-1]=b[n-1];
    for(int i=0;i+1<n;i++) {
        if(a[i]>a[i+1]) {
            p[i+1]=a[i+1];
        }
    }
    for(int i=n-1;i>=1;i--) {
        if(b[i]>b[i-1]) {
            p[i-1]=b[i-1];            
        }
    }
    int qq=0;
    for(int i=0;i<n;i++) {
        if(p[i]==-1) {
            aa[++qq]=(n_t){std::max(a[i],b[i]),i};
        } else {
            vq[p[i]]=1;
        }
    }
    std::sort(aa+1,aa+qq+1,cmp);
    int cc=1;
    for(int i=0;i<n;i++) {
        if(vq[i]==0) {
            p[aa[cc].b]=i;
            cc++;
        }
    }
    assert(cc==qq+1);
    std::vector<int> as;
    for(int i=0;i<n;i++) as.push_back(p[i]);
    return as;
}
