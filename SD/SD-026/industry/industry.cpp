#include<bits/stdc++.h>
using namespace std;
bool MBG;
#define vec vector
#define pb push_back
#define eb emplace_back
#define SZ(a) ((int)((a).size()))
#define all(a) (a).begin(),(a).end()
#define pii pair<int,int>
#define x first
#define y second
#define exc(e) if(e)continue;
#define stop(e) if(e)break;
#define ret(e) if(e)return;
#define deb(v) cerr<<#v<<'='<<(v)<<"; "
#define debl(v) cerr<<#v<<'='<<(v)<<";\n"
#define inf ((long long)(1.1e18))
#define int long long
template<typename T>bool Min(T &x,T y){return x>y?x=y,1:0;}
template<typename T>bool Max(T &x,T y){return x<y?x=y,1:0;}
const int mod=998244353;
void Add(int &x,int y){x=x+y<mod?x+y:x+y-mod;}
int fpm(int x,int y){int ans=1;for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)ans=1ll*ans*x%mod;return ans;}

int C;


int n,q;
vec<int> g[100010];
int dep[100010],f[100010];
void dfs(int u,int fa){
    f[u]=fa;
    dep[u]=dep[fa]+1;
    for(auto v:g[u]){
        exc(v==fa);
        dfs(v,u);
    }
}
vec<int> extractPath(int u,int v){
    vec<int> p;
    while(u!=v){
        if(dep[u]<dep[v])swap(u,v);
        p.eb(u);
        u=f[u];
    }
    p.eb(u);
    return p;
}

namespace Stargraph{
    int rt;
    void init(){
        rt=1;
        for(int i=1;i<=n;i++){
            if(SZ(g[i])>=2)rt=i;
        }
    }
    int query(int r,int x){
        if(x==r)return 1;
        if(r==rt){
            return 2;
        }
        if(x==rt){
            return 2;
        }
        return 3;
    }
}
namespace R1{
    void init(){
    }
    int query(int r,int x){
        return r==x?0:inf;
    }
}
namespace N3{
    pii Subt;
    int Fa[2010][2010];
    int Id[2010][2010];
    int mem[6010][6010],tot;
    vec<int> sb;
    void dfs2(int u,int fa){
        for(auto v:g[u]){
            exc(v==fa);
            dfs2(v,u);
        }
        sb.eb(u);
    }
    vec<int> ExtractSubt(int r,int u){
        sb.clear();
        dfs2(u,r);
        assert(sb.back()==u);
        sb.pop_back();
        return sb;
    }
    bool cmp(int r1,int u,int r2,int v){
        // >
        r1=Fa[r1][u];
        r2=Fa[r2][v];
        int t1=Id[r1][u],t2=Id[r2][v];
        if(mem[t1][t2]!=-1)return mem[t1][t2];
        assert(t1!=0&&t2!=0);

        auto A=ExtractSubt(r1,u);
        auto B=ExtractSubt(r2,v);
        // deb(r1),deb(u),deb(r2),debl(v);
        // for(auto x:B)deb(x);
        // cerr<<'\n';

        stable_sort(all(A),[&](auto x,auto y){
            return cmp(r1,x,r1,y);
        });
        stable_sort(all(B),[&](auto x,auto y){
            return cmp(r2,x,r2,y);
        });
        for(int i=0;i<min(SZ(A),SZ(B));i++){
            if(cmp(r2,B[i],r1,A[i]))return mem[t1][t2]=0;
            if(cmp(r1,A[i],r2,B[i]))return mem[t1][t2]=1;
        }
        return mem[t1][t2]=SZ(A)>SZ(B);
    }
    void dfs(int u,int fa,int rt){
        Fa[rt][u]=fa;
        if(fa==rt){
            Id[fa][u]=++tot;
            assert(tot<=6000);
        }
        for(auto v:g[u]){
            exc(v==fa);
            dfs(v,u,rt);
        }
    }
    void init(){
        memset(mem,-1,sizeof mem);
        for(int i=1;i<=n;i++){
            dfs(i,i,i);
        }
    }
    int query(int r,int x){
        int ans=1;
        for(int y=1;y<=n;y++){
            ans+=cmp(r,y,r,x);
        }
        return ans;
    }
}

int calc(int x,int y){
    if(C==1)return Stargraph::query(x,y);
    else if(C>=5&&C<=8)return N3::query(x,y);
}

int cnt[100010];
void work(){
    cin>>n;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        g[u].eb(v),g[v].eb(u);
    }
    int leaves=0;
    for(int i=1;i<=n;i++)leaves+=SZ(g[i])==1;
    cin>>q;

    dfs(1,0);

    if(C==1)Stargraph::init();
    else if(C==2)R1::init();
    else if(C>=5&&C<=8)N3::init();

    while(q--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        vec<int> P={s},Q={t};
        if(ox)P=extractPath(s,t);
        if(oy)Q=extractPath(s,t);
        int ans=0;
        if(C==2){
            for(auto x:P)++cnt[x];
            for(auto x:Q)ans+=cnt[x];
            for(auto x:P)cnt[x]=0;
            cout<<ans<<'\n';
            continue;
        }
        for(auto x:P){
            for(auto y:Q){
                ans+=calc(x,y)<=r;
            }
        }
        cout<<ans<<'\n';
    }
}
bool MED;
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T=1;cin>>C;while(T--)work();
    // cerr<<"MEMORY:"<<abs(&MBG-&MED)/1048576.0<<" MB\n";
}