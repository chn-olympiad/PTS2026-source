#include <bits/stdc++.h>
#define ll long long
#define pb push_back
#define fi first
#define se second
#define vi vector<int>
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;
const int inf=0x3f3f3f3f,N=100005;
const ll INF=0x3f3f3f3f3f3f3f3f;
int C,n,m,dd[N],ff[N];
vector<int> v[N];
vi path(int x,int y){
    vi vl,vr;
    if(dd[x]<dd[y]) swap(x,y);
    while(dd[x]>dd[y]) vl.pb(x),x=ff[x];
    while(x!=y) vl.pb(x),vr.pb(y),x=ff[x],y=ff[y];
    vl.pb(x);
    reverse(vr.begin(),vr.end());
    for(int z:vr) vl.pb(z);
    // for(int z:vl) assert(z);
    return vl;
}
void dfs0(int x,int fa){
    dd[x]=dd[fa]+1,ff[x]=fa;
    for(int y:v[x]) if(y!=fa) dfs0(y,x);
}
namespace solve1{
    const int N=2005;
    int d[N],id[N],fa[N];
    bitset<N> vis[N],res[N];
    vector<int> u[N];
    void dfs(int x,int fa){
        for(int y:v[x]){
            if(y==fa) continue;
            d[y]=d[x]+1,dfs(y,x);
            if(C==5||C==6){
                for(int z:u[y])
                    u[x].pb(z);
                u[x].pb(y);
            }else
                u[x].pb(y);
        }
    }
    bool cmp(int x,int y){
        if(vis[x][y]) return res[x][y];
        vis[x][y]=1;
        sort(u[x].begin(),u[x].end(),cmp);
        reverse(u[x].begin(),u[x].end());
        sort(u[y].begin(),u[y].end(),cmp);
        reverse(u[y].begin(),u[y].end());
        for(int i=0;i<u[x].size()&&i<u[y].size();i++){
            if(cmp(u[x][i],u[y][i])) return res[x][y]=1;
            if(cmp(u[y][i],u[x][i])) return res[x][y]=0;
        }
        return res[x][y]=(u[x].size()<u[y].size());
    }
    void Main(){
        for(int s,t,ox,oy,lim;m--;){
            cin>>s>>t>>ox>>oy>>lim;
            for(int i=1;i<=n;i++) u[i].clear(),vis[i].reset();
            dfs(s,0);
            int rk=1;
            for(int i=1;i<=n;i++) if(i!=t) rk+=cmp(t,i);
            // debug("= %d\n",rk);
            printf("%d\n",rk<=lim);
        }
    }
}
namespace solve2{
    void Main(){
        for(int s,t,ox,oy,lim;m--;){
            cin>>s>>t>>ox>>oy>>lim;
            if(ox==0&&oy==0) printf("%d\n",s==t);
            else if(ox==1&&oy==1){
                auto u=path(s,t);
                printf("%d\n",(int)u.size());
            }else puts("1");
        }
    }
}
namespace solve3{
    int rt;
    void Main(){
        for(int i=1;i<=n;i++) if(v[i].size()>1){ rt=i; break; }
        for(int s,t,ox,oy,lim;m--;){
            cin>>s>>t>>ox>>oy>>lim;
            vi vs,vt;
            if(ox==0) vs.pb(s);
            else vs=path(s,t);
            if(oy==0) vt.pb(t);
            else vt=path(s,t);
            int ans=0;
            for(int x:vs){
                for(int y:vt){
                    int rk;
                    if(n==2){
                        rk=(x==y?1:2);
                    }else{
                        if(x==rt) rk=(y==rt?1:2);
                        else rk=(y==x?1:(y==rt?2:3));
                    }
                    ans+=(rk<=lim);
                }
            }
            printf("%d\n",ans);
        }
    }
}
// namespace solve4{
//     int md[N],mu[N],sn[N],su[N];
//     void dfs(int x,int fa){
//         for(int y:v[x]){
//             if(y==fa) continue;
//             dfs(y,x);
//             if(md[y]>md[x]) sn[x]=y;
//             md[x]=max(md[x],md[y]);
//         }
//         md[x]++;
//     }
//     void dfs2(int x,int fa){
//         int mc=0;
//         for(int y:v[x]){
//             if(y==fa) continue;
//             if(y!=sn[x]) mc=max(mc,md[y]);
//         }
//         for(int y:v[x]){
//             if(y==fa) continue;
//             mu[y]=max(mu[x],mc)+1;
//             dfs2(y,x);
//         }
//     }
//     vi tx,ty;
//     bool cmp(pair<int,int> x,pair<int,int> y){
//         int wx=(x.se?mu[x.fi]:md[x.fi]),(y.se?mu[y.fi]:md[y.fi]);
//         for(int i:v[x.fi]){
            
//         }
//         if(<) return 1;
//     }
//     void Main(){
//         dfs(1,0);
//         dfs2(1,0);
//         for(int i=1;i<=n;i++){
//         }
//     }
// }
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>C>>n;
    for(int i=1,x,y;i<n;i++)
        cin>>x>>y,v[x].pb(y),v[y].pb(x);
    dfs0(1,0);
    cin>>m;
    if(C==1) solve3::Main();
    else if(C==2) solve2::Main();
    // else if(C<=4) solve4::Main();
    else if(5<=C&&C<=8) solve1::Main();
    // else if(C<=11) solve3::Main();
    cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
    return 0;
}