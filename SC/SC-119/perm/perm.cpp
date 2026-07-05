#include "perm.h"
#include<cstdio>
#include<cstring>
#include<algorithm>
#define pb push_back
using vec=std::vector<int>;
#define db(x...) fprintf(stderr,x)
void init(int c,int t) {
    return;
}
const int N=3e4+11;
int a[N],pr[N],sf[N];
vec blk;
int qr(int l,int r) { return query(l-1,r-1); }
vec perm(int n) {
    int p=0;
    sf[1]=pr[n]=n;
    for(int i=n-1;i>=1;i--) {
        pr[i]=qr(1,i);
        if(!pr[i]) { p=i; break; }
    }
    a[++p]=0;
    for(int i=2;i<=p;i++) sf[i]=qr(i,n);
    int l=p,r=p;
    // db(" => %d\n",p);
    for(int x=1;x<n;x++) {
        if(pr[r]>x&&sf[l]>x) {
            int t=blk.back();
            a[t]=x;
            blk.pop_back();
            continue;
        }
        if(pr[r]==x) {
            r++;
            while(pr[r]==x) blk.pb(r++);
            a[r]=x;
        }
        else {
            l--;
            while(sf[l]==x) blk.pb(l--);
            a[l]=x;
        }
        // db("%d: [%d %d]\n",x,l,r);
    }
    // for(auto t:blk) db("? %d\n",t);
    // for(int i=1;i<=n;i++)
    //     db("%d%c",a[i]," \n"[i==n]);
    vec q;
    for(int i=1;i<=n;i++) q.pb(a[i]);
    return q;
}
