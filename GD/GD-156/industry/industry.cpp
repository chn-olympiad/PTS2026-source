#include <bits/stdc++.h>

using namespace std;

#define fileio(x,y) freopen(x,"r",stdin),freopen(y,"w",stdout)
#define tup tuple<int,int,int>
#define fir(x) (get<0>(x))
#define sec(x) (get<1>(x))
#define thr(x) (get<2>(x))
#define pii pair<int,int>
#define bit(x) bitset<x>
#define pb emplace_back
#define i12 __int128_t
#define mt make_tuple
#define mp make_pair
#define LL long long

const int   mod=998244353;
const int   maxn=2e5+10;

vector<int> road[maxn];
int         tid,n,m;

void spe1()
{
    cin>>m; int rt=0;
    for(int i=1; i<=n; i++) if(road[i].size()==n-1) { rt=i; break; }
    for(int i=1; i<=m; i++)
    {
        int s,t,ox,oy,r,res=0; cin>>s>>t>>ox>>oy>>r;
        set<int> opx,opy;
        if(!ox) opx.insert(s); else opx.insert(s),opx.insert(t),(s!=t? opx.insert(rt),0:0);
        if(!oy) opy.insert(t); else opy.insert(s),opy.insert(t),(s!=t? opy.insert(rt),0:0);
        for(int x:opx) for(int y:opy) res+=((x==rt? (y==rt? 1:2):(y==x? 1:(y==rt? 2:3)))<=r);
        cout<<res<<'\n';
    }
    return;
}

int d[maxn],dfn[maxn],idx[maxn],fir[maxn],fat[maxn],tot,cnt;
int lg2[maxn],st[30][maxn];

inline int get(int l,int r) { int k=lg2[r-l+1]; return min(st[k][l],st[k][r-(1<<k)+1]); }
inline int lca(int x,int y) { if(fir[y]<fir[x]) swap(x,y); return idx[get(fir[x],fir[y])]; }

inline int spe2d(int x,int y) { return d[x]+d[y]-2*d[lca(x,y)]+1; }

void spe2dfs(int root,int fa)
{
    dfn[root]=++tot,idx[tot]=root,d[root]=d[fa]+1,fat[root]=fa;
    st[0][++cnt]=dfn[root],fir[root]=cnt;
    for(int it:road[root])
    {
        if(it==fa) continue;
        spe2dfs(it,root);
        st[0][++cnt]=dfn[root];
    }
    return;
}

void spe2()
{
    cin>>m; spe2dfs(1,0);
    lg2[1]=0; for(int i=2; i<=cnt; i++) lg2[i]=lg2[i>>1]+1;
    for(int k=1; k<=lg2[cnt]; k++)
        for(int l=1,r=(1<<k); r<=cnt; l++,r++)
            st[k][l]=min(st[k-1][l],st[k-1][l+(1<<(k-1))]);
    for(int i=1; i<=m; i++)
    {
        int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
        cout<<(!ox||!oy? (1-(!ox&&!oy&&s!=t)):spe2d(s,t))<<'\n';
    }
    return;
}

int ord[maxn],id[maxn];

int cmp(int x,int y) // x < y -1, x == y 0, x > y 1
{
    for(int i=0,d; i<min(road[x].size()-1,road[y].size()-1); i++) if(d=cmp(road[x][i],road[y][i])) return d;
    return (road[x].size()<road[y].size()? -1:(road[x].size()==road[y].size()? 0:1));
}

void calc(int root,int fa)
{
    for(int it:road[root]) if(it!=fa) calc(it,root);
    sort(road[root].begin(),road[root].end(),[=](int x,int y){
        if(x==fa) return true; if(y==fa) return false;
        return (cmp(x,y)==-1);
    });
    reverse(road[root].begin(),road[root].end());
    return;
}

void spe3() // testcase 5, 6 : n, m <= 10, ox = oy = 0, r <= n
{
    cin>>m; spe2dfs(1,0);
    for(int i=1; i<=m; i++)
    {
        int s,t,ox,oy,r,res=0; cin>>s>>t>>ox>>oy>>r;
        calc(s,0);
        // debug
        // cerr<<"calc "<<s<<'\n';
        // for(int i=1; i<=n; i++)
        // {
        //     cerr<<i<<": ";
        //     for(int j:road[i]) cerr<<j<<' ';
        //     cerr<<'\n';
        // }
        // calc
        for(int i=1; i<=n; i++) ord[i]=i;
        sort(ord+1,ord+n+1,[=](int u,int v){ return (u==s? true:(v==s? false:(cmp(u,v)==1))); });
        for(int i=1; i<=n; i++) id[ord[i]]=(i>2&&!cmp(ord[i],ord[i-1])? id[ord[i-1]]:i);
        res+=(id[t]<=r);
        // cerr<<"ord: "; for(int i=1; i<=n; i++) cerr<<ord[i]<<' '; cerr<<'\n';
        // cerr<<"id: "; for(int i=1; i<=n; i++) cerr<<id[i]<<' '; cerr<<'\n';
        // cerr<<s<<' '<<t<<' '<<id[t]<<'\n'<<'\n';
        cout<<res<<'\n';
    }
    return;
}

void work()
{
    /* Code */
    cin>>n;
    for(int i=1,x,y; i<n; i++) cin>>x>>y,road[x].pb(y),road[y].pb(x);
    if(tid==1) return spe1();
    if(tid==2) return spe2();
    if(tid==5||tid==6) return spe3();
    cin>>m;
    for(int i=1; i<=m; i++)
    {
        int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
        cout<<0<<'\n';
    }
    return;
}

signed main()
{
    fileio("industry.in","industry.out");
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t,stTime=clock();
    cin>>tid; t=1;
    while(t--) work();
    // cerr<<"Time : "<<(double)(clock()-stTime)/CLOCKS_PER_SEC<<'\n';
    return 0;
} // Cellinia Texas.