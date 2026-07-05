#include<bits/stdc++.h>
using namespace std;
#define pb push_back
#define all(x) x.begin(),x.end()
constexpr int N=100009;
int n,m,fa[N],d[N],p[N][20];
vector<int> to[N];
void solve1(){
    cin>>n;
    vector<int> deg(n);
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        deg[u]++; deg[v]++;
    }
    int rt=0;
    for(int i=1;i<=n;i++){
        if(deg[i]==n-1) rt=i;
    }
    int q;
    cin>>q;
    while(q--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        vector<int> stx,sty;
        if(ox){
            if(s==t){
                stx.push_back(t);
            }
            else if(s==rt||t==rt){
                stx.push_back(rt);
                if(s+t!=2*rt) stx.push_back(s+t-rt);
            }
            else{
                stx.push_back(rt);
                stx.push_back(s); stx.push_back(t);
            }
        }
        else stx.push_back(s);
        if(oy){
            if(s==t){
                sty.push_back(t);
            }
            else if(s==rt||t==rt){
                sty.push_back(rt);
                if(s+t!=2*rt) sty.push_back(s+t-rt);
            }
            else{
                sty.push_back(rt);
                sty.push_back(s); sty.push_back(t);
            }
        }
        else sty.push_back(t);
        int ans=0;
        for(int j=0;j<stx.size();j++){
            for(int k=0;k<sty.size();k++){
                if(stx[j]==sty[k]) ans+=(1<=r);
                else if(stx[j]==rt) ans+=(2<=r);
                else if(sty[k]==rt) ans+=(2<=r);
                else ans+=(3<=r);
            }
        }
        cout<<ans<<"\n";
    }
}
void dfs(int u,int par){
    fa[u]=par; d[u]=d[par]+1;
    p[u][0]=par;
    for(int i=1;(1<<i)<=d[u];i++){
        p[u][i]=p[p[u][i-1]][i-1];
    }
    for(auto v:to[u]){
        if(v^par) dfs(v,u);
    }
}
int lca(int x,int y){
    if(d[x]<d[y]) swap(x,y);
    for(int i=18;i>=0;i--){
        if(d[p[x][i]]>=d[y]) x=p[x][i];
    }
    if(x==y) return x;
    for(int i=18;i>=0;i--){
        if(p[x][i]^p[y][i]){
            x=p[x][i];
            y=p[y][i];
        }
    }
    return p[x][0];
}
void solve2(){
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        to[u].pb(v);
        to[v].pb(u);
    }
    vector<int> cnt(n+1);
    dfs(1,0);
    int q; cin>>q;
    while(q--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(!ox&&!oy){
            if(s==t) cout<<1<<"\n";
            else cout<<0<<"\n";
            continue;
        }
        int x=lca(s,t),ret=1;
        int tmps=s,tmpt=t;
        vector<int> v;
        while(tmps!=x){
            cnt[tmps]++;
            v.pb(tmps);
            ret++;
            tmps=fa[tmps];
        }
        while(tmpt!=x){
            cnt[tmpt]++;
            v.pb(tmpt);
            ret++;
            tmpt=fa[tmpt];
        }
        v.pb(x);
        cnt[x]++;
        if(ox&&oy) cout<<ret<<"\n";
        else{
            if(!ox) cout<<cnt[s]<<"\n";
            else cout<<cnt[t]<<"\n";
        }
        for(auto jb:v) cnt[jb]=0;
    }
}
const int M=2009;
int f[M][M],rk[M],lf[N];
// #include<bits/extc++.h>
// using namespace __gnu_cxx;
vector<int> sbt[N];
void dfs4(int u,int par){
    d[u]=d[par]+1;
    bool nlf=0;
    for(auto v:to[u]){
        if(v^par){
            dfs4(v,u);
            sbt[u].pb(v);
            lf[u]+=lf[v];
            for(auto j:sbt[v]) sbt[u].pb(j);
            // sbt[u].append(sbt[v]);
            nlf=1;
        }
    }
    if(nlf) lf[u]=1;
}
unordered_map<int,int> known;
int cmp(int x,int y){//0 表示小于，1 表示等于，2 表示大于
    if(known.count(x*M+y)) return known[x*M+y];
    else if(known.count(y*M+x)) return 2-known[y*M+x];
    int szx=sbt[x].size(),szy=sbt[y].size();
    if(lf[x]!=szx&&lf[y]!=szy){
        if(lf[x]<lf[y]) return known[x*M+y]=0;
        else if(lf[x]>lf[y]) return known[x*M+y]=2;
    }
    else if(lf[x]==szx&&lf[y]==szy){
        if(szx>szy) return known[x*M+y]=2;
        if(szx<szy) return known[x*M+y]=0;
        return known[x*M+y]=1;
    }
    for(int i=0;i<min(szx,szy);i++){
        int now=cmp(sbt[x][i],sbt[y][i]);
        if(now==0) return known[x*M+y]=0;
        else if(now==2) return known[x*M+y]=2;
    }
    if(szx>szy) return known[x*M+y]=2;
    if(szx<szy) return known[x*M+y]=0;
    return known[x*M+y]=1;
}
int dfn[N],timer=0;
void dfs_op(int u,int fa){
    dfn[u]=++timer;
    for(auto v:to[u]){
        if(v==fa) continue;
        dfs_op(v,u);
    }
}
void solve4(){
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        to[u].pb(v);
        to[v].pb(u);
    }
    int q; cin>>q;
    vector<bool> ques(n+1);
    vector<int> xx(q+1),yy(q+1),rr(q+1);
    for(int i=1;i<=q;i++){
        int x,y,ox,oy,r;
        cin>>x>>y>>ox>>oy>>r;
        ques[x]=1;
        xx[i]=x;
        yy[i]=y;
        rr[i]=r;
    }
    vector<int> ask;
    for(int i=1;i<=n;i++) if(ques[i]) ask.pb(i);
    dfs_op(1,0);
    sort(all(ask),[&](int x,int y){return dfn[x]<dfn[y];});
    for(auto i:ask){
        known.clear();
        for(int i=1;i<=n;i++) sbt[i].clear(),lf[i]=0;
        dfs4(i,0);
        for(int j=1;j<=n;j++) rk[j]=j;
        sort(rk+1,rk+1+n,[&](int x,int y){return d[x]>d[y];});
        for(int j=1;j<=n;j++){
            // if(sbt[rk[j]]==lsbt[rk[j]]) continue;
            sort(all(sbt[rk[j]]),[&](int x,int y){
                return cmp(x,y)==2;
            });
        }
        f[i][i]=1;
        int nowsame=1;
        for(int j=1;j<n;j++){
            if(j!=1&&cmp(sbt[i][j-1],sbt[i][j-2])==1) nowsame++;
            else nowsame=1;
            f[i][sbt[i][j-1]]=j-nowsame+2;
        }
        // cerr<<i<<"\n";
    }
    for(int i=1;i<=q;i++){
        cout<<(f[xx[i]][yy[i]]<=rr[i]?1:0)<<"\n";
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int c; cin>>c;
    if(c==1) solve1();
    else if(c==2) solve2();
    // else if(c==3||c==4) solve3();
    else solve4();
}