#include "perm.h"
#include <bits/stdc++.h>
#define pii pair<int,int>
#define mkp make_pair
#define fir first
#define sec second
using namespace std;

const int MAXN=3e4+5;

void init(int c, int t) {
    return;
}

pii lim[MAXN];
int d[MAXN];

pii mge(pii x,pii y){
    return mkp(max(x.fir,y.fir),min(x.sec,y.sec));
}//
bool cmp(int x,int y){return lim[x]<lim[y];}

vector<int> cor(int n){
    vector<int> res;
    for(int i=0;i<n;++i) d[i]=i;
    sort(d,d+n,cmp);
    priority_queue<pii > q;
    int j=0,x;
    for(int i=0;i<n;++i){
        while(j<n && lim[d[j]].fir<=i) q.push(mkp(-lim[d[j]].sec,d[j])),++j;
        x=q.top().sec;q.pop();
        res.push_back(x);
    }
    //for(int v:res) printf("%d ",v);
    //printf("\n");
    return res;
}//

pii leftfind(int l,int r,int x,int n){
    int t;
    int mid,i=0;
    while(i<l){//111000
        mid=(l+i+1)>>1;
//        printf("(%d,%d)\n",l,mid);
        t=query(mid,r);
        if(t>x) i=mid;
        else l=mid-1;
    }
//    printf("(%d,%d)\n",l,r);
    t=query(l,r);
    if(t>x) return mkp(l,t);
    return mkp(-1,0);
}//
pii rightfind(int l,int r,int x,int n){
    int t;
    int mid,i=n;
    while(r<i){//000111
        mid=(r+i)>>1;
//        printf("(%d,%d)\n",l,mid);
        if(mid<n) t=query(l,mid);
        else t=1e9;
        if(t>x) i=mid;
        else r=mid+1;
    }
//    printf("(%d,%d)\n",l,r);
    if(r<n) return mkp(r,query(l,r));
    return mkp(-1,0);
}//

vector<int> perm(int n) {
    for(int i=0;i<n;++i) lim[i]=mkp(0,n-1);

    int l,r,mx=1;
    l=rightfind(0,0,0,n).fir;
    r=l;lim[0]=mkp(l,l);
    pii t;
    while(mx<n){
        t=leftfind(l,r,mx,n);
        if(t.fir==-1) t=rightfind(l,r,mx,n),r=t.fir;
        else l=t.fir;
//        printf("{%d,%d}\n",l,r);
        lim[mx]=mkp(t.fir,t.fir);
        for(int i=mx;i<t.sec;++i) lim[i]=mge(lim[i],mkp(l,r));
        mx=t.sec;
    }
    return cor(n);
}
