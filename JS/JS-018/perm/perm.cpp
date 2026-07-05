#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
vector <int> p;
bool usednum[30005];
int ql[30005],qr[30005];
void init(int c,int t) {
    return ;
}
vector <int> perm(int n) {
    p.clear();
    memset(usednum,0,sizeof(usednum));
    for(int i=1;i<=n;++i) p.push_back(-1);
    int r;
    qr[n-1]=n;
    for(int i=n-2;;--i) {
        int u=query(0,i);
        qr[i]=u;
        if(!u) {
            r=i+1;
            break;
        }
    }
    p[r]=0;
    int lstq=query(r,n-1);
    usednum[0]=true;
    for(int i=r-1;i>=0;--i) {
        int u;
        if(i) u=query(i,n-1);
        else u=n;
        ql[i]=u;
        if(u!=lstq) p[i]=lstq,usednum[lstq]=true;
        lstq=u;
    }
    lstq=qr[r];
    for(int i=r+1;i<n;++i) {
        int u=qr[i];
        if(u!=lstq) p[i]=lstq,usednum[lstq]=true;
        lstq=u;
    }
    int llp=r,rrp=r;
    while(llp && p[llp]!=-1) --llp;
    while(rrp<n-1 && p[rrp]!=-1) ++rrp;
    for(int i=0;i<n;++i)
        if(!usednum[i]) {
            if(p[llp]==-1 && ql[llp]<i) {
                p[llp]=i;
                while(llp && p[llp]!=-1) --llp;
            }
            else {
                p[rrp]=i;
                while(rrp<n-1 && p[rrp]!=-1) ++rrp;
            }
        }
    return p;
}