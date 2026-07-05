#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

const int N = 3e4 + 5;
int kase,T,n;
void init(int c,int t) { kase = c,T = t; }

int a[N],b[N][2];

map<pair<int,int>,int> Qres,Qvis;
inline int Q(int l,int r)
{
    if(Qvis[{l,r}]) return Qres[{l,r}]; Qvis[{l,r}] = 1;
    return Qres[{l,r}] = query(l - 1,r - 1); 
}

void solve_init()
{
    for(int i = 1; i <= n; i++) b[i][0] = b[i][1] = -1;
    memset(a,-1,sizeof(int) * (n + 1));
    Qres.clear(); Qvis.clear();
}
class SegmentTree
{
    private:
        int minn[N << 2],maxn[N << 2],tgmin[N << 2],tgmax[N << 2];
        inline int ls(int p) { return p << 1; }
        inline int rs(int p) { return p << 1 | 1; }
        inline void add_tag_max(int p,int v) { maxn[p] = max(maxn[p],v); tgmax[p] = max(tgmax[p],v); }
        inline void add_tag_min(int p,int v) { minn[p] = min(minn[p],v); tgmin[p] = min(tgmin[p],v); }
        inline void push_down(int p)
        {
            if(tgmin[p] != n) { add_tag_min(ls(p),tgmin[p]); add_tag_min(rs(p),tgmin[p]); tgmin[p] = n; }
            if(tgmax[p] != 1) { add_tag_max(ls(p),tgmax[p]); add_tag_max(rs(p),tgmax[p]); tgmax[p] = 1; }
        }
        void build(int p,int pl,int pr)
        {
            minn[p] = tgmin[p] = n,maxn[p] = tgmax[p] = 1;
            if(pl == pr) return;
            int mid = (pl + pr) >> 1;
            build(ls(p),pl,mid); build(rs(p),mid + 1,pr);
        }
        void tmin(int l,int r,int v,int p,int pl,int pr)
        {
            if(l <= pl && pr <= r) { add_tag_min(p,v); return; }
            int mid = (pl + pr) >> 1; push_down(p);
            if(l <= mid) tmin(l,r,v,ls(p),pl,mid);
            if(mid < r) tmin(l,r,v,rs(p),mid + 1,pr);
        }
        void tmax(int l,int r,int v,int p,int pl,int pr)
        {
            if(l <= pl && pr <= r) { add_tag_max(p,v); return; }
            int mid = (pl + pr) >> 1; push_down(p);
            if(l <= mid) tmax(l,r,v,ls(p),pl,mid);
            if(mid < r) tmax(l,r,v,rs(p),mid + 1,pr);
        }
        int qmin(int d,int p,int pl,int pr)
        {
            if(pl == pr && pl == d) return minn[p];
            int mid = (pl + pr) >> 1; push_down(p);
            if(d <= mid) return qmin(d,ls(p),pl,mid);
            else return qmin(d,rs(p),mid + 1,pr);
        }
        int qmax(int d,int p,int pl,int pr)
        {
            if(pl == pr && pl == d) return maxn[p];
            int mid = (pl + pr) >> 1; push_down(p);
            if(d <= mid) return qmax(d,ls(p),pl,mid);
            else return qmax(d,rs(p),mid + 1,pr);
        }
    public:
        inline void init() { build(1,1,n); }
        inline void tmin(int l,int r,int v) { tmin(l + 1,r + 1,v,1,1,n); }
        inline void tmax(int l,int r,int v) { tmax(l + 1,r + 1,v,1,1,n); }
        inline int qmin(int d) { return qmin(d + 1,1,1,n); }
        inline int qmax(int d) { return qmax(d + 1,1,1,n); }
} Tr;
void mark(int l,int r)
{
    int x = Q(l,r) - 1;
    Tr.tmax(0,x,l);
    Tr.tmin(0,x,r);
    b[x + 1][0] = l,b[x + 1][1] = r;
}
int lst[N],nxt[N];
void Fill()
{
    vector<array<int,3> > g;
    for(int i = 1; i < n; i++) nxt[i] = i + 1;
    for(int i = 2; i <= n; i++) lst[i] = i - 1;
    for(int i = 0; i < n; i++)
    {
        int l = Tr.qmax(i),r = Tr.qmin(i);
        if(l == r) a[l] = i,nxt[lst[l]] = nxt[l],lst[nxt[l]] = lst[l];
        else g.push_back({l,r,i});
    }
        
    sort(g.begin(),g.end(),[] (array<int,3> &x,array<int,3> &y) {
        return x[1] == y[1]? x[0] < y[0] : x[1] < y[1];
    });
    int ccc = 0;
    for(array<int,3> &A : g)
    {
        int l = A[0],r = A[1],v = A[2];
        int l2 = b[v][0],r2 = b[v][1]; bool flag = 0;
        for(int i = l; i <= r && i; i = nxt[i])
            if(a[i] == -1 && !(l2 <= i && i <= r2))
            {
                a[i] = v; flag = 1; 
                nxt[lst[i]] = nxt[i]; lst[nxt[i]] = lst[i];
                break;
            } 
    }
}
int get0()
{
    int l = 1,r = n,mid;
    while(l < r)
    {
        mid = (l + r) >> 1;
        if(Q(l,mid) > 0) r = mid;
        else if(l + 1 == r) l = mid + 1;
        else l = mid;
    }
    return l;
}
vector<int> perm(int tn)
{
    n = tn; solve_init(); Tr.init();

    int id0 = get0();
    int l = id0,r = id0; mark(l,r);
    for(int x = 1; x < n; x++)
    {
        int flag = 0;
        if(Q(l,r) > x || l == 1 && r == n) flag = 3;

        if(!flag)
        {
            if(Q(l,n) > x)
            {
                int pr = r + 1;
                while(!flag && pr <= n)
                    if(Q(l,pr) <= x) pr++; else break;  
                r = pr; Tr.tmax(x,x,r),Tr.tmin(x,x,r);
            }
            else if(Q(1,r) > x)
            {
                int pl = l - 1;
                while(!flag && pl >= 1)
                    if(Q(pl,r) <= x) pl--; else { flag = 1; break; }
                l = pl; Tr.tmax(x,x,l),Tr.tmin(x,x,l); 
            }
        }
        mark(l,r);
    }

    Fill();

    vector<int> ans;
    for(int i = 1; i <= n; i++) ans.push_back(a[i]);
    // cout << "done.\n";
    return ans;
}
/*
g++ grader-help.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

{
    g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
    ./perm < perm2.in > perm2.out
}
{
    g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
    ./perm < hack.in
}

./perm < hack.in > hack.out

*/
