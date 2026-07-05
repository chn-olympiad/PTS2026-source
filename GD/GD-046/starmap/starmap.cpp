#include <bits/stdc++.h>
#include "starmap.h"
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
void flp(vct <int> w)
{
    for(auto &i:w) i++;
    invert(w);
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    For_(i,0,m) u[i]--,v[i]--;
    vct <vct<int> > b(n);
    For_(i,0,n) { b[i].clear(); b[i].resize(n,1); }
    For_(i,0,m) b[u[i]][v[i]]^=1,b[v[i]][u[i]]^=1;
    vct <int> deg(n,n-1);
    For_(i,0,m) deg[u[i]]--,deg[v[i]]--;
    int cnt=0; For_(i,0,n) cnt+=(deg[i]&1); cnt>>=1;
    if(k&1)
    {
        // printf("cnt=%d\n",cnt);
        // printf("%d,%d\n",k*(k-1)/2,n*(n-1)/2-m);
        bool f1=( (!cnt) && (!((k*(k-1)/2)&1)) && ((n*(n-1)/2-m)&1) );
        bool f2=( (!f1) && (!((k*(k-1)/2)&1)) && ((cnt^(n*(n-1)/2-m))&1) );
        report(n*(n-1)/2-cnt-(f1?3:0)-(f2?1:0));
    }
    else
    {
        bool f=( (!((k*(k-1)/2)&1)) && ((n*(n-1)/2-m)&1) );
        report(n*(n-1)/2-(f?1:0));
    }
    if(k==3)
    {
        vct <int> h;
        For_(i,0,n) if(deg[i]&1) h.pb(i);
        int len=sz(h);
        for(int i=0;i<len;i+=2)
            b[h[i]][h[i+1]]^=1,b[h[i+1]][h[i]]^=1;
        For_(i,0,n)
        {
            int x=-1;
            For_(j,i+1,n) if(b[i][j])
            {
                if(!~x) x=j;
                else
                {
                    flp((vct<int>){i,j,x});
                    b[j][x]^=1,b[x][j]^=1;
                    x=-1;
                }
            }
        }
        // For_(i,0,n) For_(j,0,n) printf("%d%c",b[i][j]," \n"[j==n-1]);
    }
    return ;
}
