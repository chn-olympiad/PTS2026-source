#include <bits/stdc++.h>
#include "perm.h"
#define For(e,e1,e2) for(int e=(e1);e<=(e2);e++)
#define For_(e,e1,e2) for(int e=(e1);e<(e2);e++)
#define Rof(e,e1,e2) for(int e=(e2);e>=(e1);e--)
#define Rof_(e,e1,e2) for(int e=(e2);e>(e1);e--)
#define LL long long
#define ULL unsigned long long
#define DB double
#define cint const int
#define cLL const long long
#define exc(e) if(e) continue
#define stop(e) if(e) break
#define ret(e) if(e) return 
#define vct vector
#define pb push_back
#define sz(ev) ((int)ev.size())
#define all(ev) ev.begin(),ev.end()
#define ft first
#define sc sceond
#define x0 __xx00__
#define x1 __xx11__
#define y0 __yy00__
#define y1 __yy11__
using namespace std;

void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    int x=0,y=n-1;
    int stt0=query(0,n-2),stt1=query(1,n-1);
    int w=0,nw=0,op=0;
    vct <int> a(n,0);
    w=min(stt0,stt1),nw=max(stt0,stt1);
    if(stt0>stt1) y--,a[n-1]=stt0,op=0;
    else x++,a[0]=stt1,op=1;
    int gs=0;
    while(x<y)
    {
        if(op) x++; else y--;
        int w0=gs; gs=0;
        if(!w0) w0=query(x,y);
        if(w0<w)
        {
            if(op) x--; else y++;
            op^=1;
            gs=w;
            w=w0;
        }
        else if(w0!=nw)
        {
            a[op?(x-1):(y+1)]=w0;
            nw=w0;
        }
    }
    // assert(x==y);
    int m=x,idx=n-1;
    vct <bool> b(n,false);
    vct <int> c(n,-1);
    For_(i,0,n) if(a[i]) c[a[i]]=i,b[a[i]]=true;
    vct <int> h;
    Rof(i,0,n-1) if(~c[i])
    {
        int k=c[i];
        if(k>m)
        {
            k--;
            while(!a[k]&&k>m) h.pb(k),k--;
        }
        else
        {
            k++;
            while(!a[k]&&k<m) h.pb(k),k++;
        }
    }
    for(auto i:h)
    {
        while(b[idx]) idx--;
        a[i]=idx; idx--;
    }
    // For_(i,0,n) printf("%d ",a[i]); printf("\n\n");
    return a;
}
