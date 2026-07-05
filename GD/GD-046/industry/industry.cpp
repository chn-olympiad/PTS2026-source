#include <bits/stdc++.h>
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

cint N=1.02e5;
int n,Q;
vct <int> v[N];
int up[N],dep[N];
void dfs0(int p,int fa)
{
    up[p]=fa,dep[p]=dep[fa]+1;
    for(auto i:v[p]) if(i!=fa)
        dfs0(i,p);
}
vct <int> gt_flw(int x,int y)
{
    vct <int> t;
    while(x!=y)
    {
        if(dep[x]<dep[y]) swap(x,y);
        t.pb(x); x=up[x];
    }
    t.pb(x);
    return t;
}
int rt;
int cal_flw(int x,int y)
{
    if(x==y) return 1;
    if(x==rt) return 2;
    return (2+(y!=rt));
}
void solve_flower()
{
    rt=0; For(i,1,n) if(sz(v[i])==n-1) rt=i;
    scanf("%d",&Q);
    while(Q--)
    {
        int _p0,_p1,o0,o1,lim; scanf("%d%d%d%d%d",&_p0,&_p1,&o0,&o1,&lim);
        auto t0=gt_flw(_p0,o0?_p1:_p0),t1=gt_flw(_p1,o1?_p0:_p1);
        int cnt=0;
        for(auto p0:t0) for(auto p1:t1)
            cnt+=(cal_flw(p0,p1)<=lim);
        printf("%d\n",cnt);
    }
}
cint N2=20;
int b[N2][N2][N2];
vct <int> g[N2][N2];
int cmp(int x,int y)
{
    int &w=b[rt][x][y];
    if(~w) return w;
    int len1=sz(g[rt][x]),len2=sz(g[rt][y]);
    For_(i,0,min(len1,len2))
    {
        int t=cmp(g[rt][x][i],g[rt][y][i]);
        if(t!=1) return (w=t);
    }
    return (w=((len1==len2)?1:((len1<len2)?0:2)));
}
bool mycmp(int x,int y)
{
    return (!cmp(x,y));
}
void dfs(int p,int fa)
{
    auto &V=g[rt][p]; V=v[p];
    if(fa) V.erase(find(all(V),fa));
    for(auto i:V)
        dfs(i,p);
    sort(all(v[p]),cmp);
}
int rk[N2][N2];
void solve_slow()
{
    for(rt=1;rt<=n;rt++)
    {
        For(i,1,n) For(j,1,n) b[rt][i][j]=-1;
        dfs(rt,0);
        For(i,1,n)
        {
            For(j,1,n) rk[rt][i]+=(!cmp(i,j));
            rk[rt][i]++;
        }
    }
    scanf("%d",&Q);
    while(Q--)
    {
        int _p0,_p1,o0,o1,lim; scanf("%d%d%d%d%d",&_p0,&_p1,&o0,&o1,&lim);
        auto t0=gt_flw(_p0,o0?_p1:_p0),t1=gt_flw(_p1,o1?_p0:_p1);
        int cnt=0;
        for(auto p0:t0) for(auto p1:t1)
            cnt+=(rk[p0][p1]<=lim);
        printf("%d\n",cnt);
    }
}
cint K=20;
int jp[K+1][N];
int jump(int x,int d)
{
    for(int i=0;d;d>>=1,i++)
        if(d&1) x=jp[i][x];
    return x;
}
int lca(int x,int y)
{
    if(dep[x]<dep[y]) swap(x,y);
    x=jump(x,dep[x]-dep[y]);
    if(x==y) return x;
    Rof(i,0,K) if(jp[i][x]!=jp[i][y])
        x=jp[i][x],y=jp[i][y];
    return up[x];
}
int dis(int x,int y)
{
    return (dep[x]+dep[y]-(dep[lca(x,y)]<<1));
}
void solve_well()
{
    For(i,1,n) jp[0][i]=up[i];
    For(j,1,K) For(i,1,n)
        jp[j][i]=jp[j-1][jp[j-1][i]];
    scanf("%d",&Q);
    while(Q--)
    {
        int _p0,_p1,o0,o1,lim; scanf("%d%d%d%d%d",&_p0,&_p1,&o0,&o1,&lim);
        if(o0&&o1) printf("%d\n",dis(_p0,_p1)+1);
        else if((!o0)&&(!o1)) printf("%d\n",(int)(_p0==_p1));
        else printf("1\n");
    }
}
void main_solve(int _tid)
{
    // printf("_tid=%d\n",_tid);
    scanf("%d",&n);
    For_(i,1,n)
    {
        int x,y; scanf("%d%d",&x,&y);
        v[x].pb(y),v[y].pb(x);
    }
    dfs0(1,0);
    if(_tid==1) return solve_flower();
    if(_tid==2) return solve_well();
    solve_slow();
}

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int _tid; scanf("%d",&_tid); main_solve(_tid);
    return 0;
}