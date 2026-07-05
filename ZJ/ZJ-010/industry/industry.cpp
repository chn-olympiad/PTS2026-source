#include<bits/stdc++.h>
#define pb push_back
#define mkp make_pair
#define pii pair<int,int>
using namespace std;
const int maxn=300005;
int N,ans[maxn];
vector<int> E[maxn];
vector<pair<pii,int>> S[maxn];
int tot;
int Dn[maxn];
int val[maxn];
vector<int> H[maxn];
vector<int> G[maxn];
int id[maxn],rk[maxn];
int sumt;
void dfs(int x,int fa){
    for(int v:E[x]) if(v!=fa) dfs(v,x),Dn[x]=max(Dn[x],Dn[v]+1);
    tot++;id[x]=tot;val[tot]=Dn[x];
    for(int v:E[x]) if(v!=fa) H[tot].pb(id[v]);
}
int gg[maxn];
void dfs2(int x,int fa){
    for(int v:E[x]) if(v!=fa){
        int lstdx=Dn[x],lstidx=id[x];
        int lstdv=Dn[v],lstidv=id[v];

        gg[v]=tot+1;
        tot++;id[x]=tot;Dn[x]=0;for(int t:E[x]) if(t!=v) Dn[x]=max(Dn[x],Dn[t]+1),H[tot].pb(id[t]);val[tot]=Dn[x];
        tot++;id[v]=tot;Dn[v]=0;for(int t:E[v])          Dn[v]=max(Dn[v],Dn[t]+1),H[tot].pb(id[t]);val[tot]=Dn[v];
        dfs2(v,x);

        Dn[x]=lstdx,Dn[v]=lstdv;
        id[x]=lstidx,id[v]=lstidv;
    }
}
int tree[maxn];
void add(int x,int y){for(;x<=sumt;x+=x&-x) tree[x]+=y;}
int query(int x){int ret=0;for(;x;x-=x&-x) ret+=tree[x];return ret;}
void dfs3(int x,int fa){
    for(auto p:S[x]){
    // for(int i=1;i<=N;i++) add(rk[id[i]],1),printf("%d %d\n",id[i],rk[id[i]]);
        // printf("? %d %d %d\n",id[p.first.first],rk[id[p.first.first]],query(rk[id[p.first.first]]-1));
        ans[p.second]+=(query(rk[id[p.first.first]]-1)+1<=p.first.second);
    // for(int i=1;i<=N;i++) add(rk[id[i]],-1);
    }
    for(int v:E[x]) if(v!=fa){
        add(rk[id[x]],-1);
        add(rk[id[v]],-1);
        add(rk[gg[v]],1);
        add(rk[gg[v]+1],1);
        int lstidx=id[x];
        int lstidv=id[v];
        id[x]=gg[v],id[v]=gg[v]+1;
        dfs3(v,x);
        id[x]=lstidx,id[v]=lstidv;
        add(rk[id[x]],1);
        add(rk[id[v]],1);
        add(rk[gg[v]],-1);
        add(rk[gg[v]+1],-1);
    }
}
vector<int> P[maxn];
bool cmp(int x,int y){
    int len0=G[x].size(),len1=G[y].size();
    for(int i=0;i<min(len0,len1);i++) if(G[x][i]!=G[y][i]){
        if(G[x][i]<G[y][i]) return 1;
        return 0;
    }
    return len0<len1;
}
void solve(){
    cin>>N;
    for(int i=1,u,v;i<N;i++) cin>>u>>v,E[u].pb(v),E[v].pb(u);
    int Q;cin>>Q;
    for(int i=1;i<=Q;i++){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        S[s].pb(mkp(mkp(t,r),i));
    }
    dfs(1,0);
    dfs2(1,0);
    // for(int i=1;i<=N;i++) printf("%d -> %d\n",i,id[i]);
    // for(int i=1;i<=N;i++){
    //     for(int j:H[id[i]]) printf("%d ",j);puts("");
    // }
    for(int i=1;i<=tot;i++) P[val[i]].pb(i);
    for(int i=0;i<=N;i++){
        for(int x:P[i]){
            for(int y:H[x]){
                // assert(val[y]+1<=val[x]);
                G[x].pb(rk[y]);
            }
            sort(G[x].begin(),G[x].end(),[](int x,int y){return x>y;});
        }
        sort(P[i].begin(),P[i].end(),cmp);
        for(int j=0;j<P[i].size();j++) {
            if(j==0||!(!cmp(P[i][j-1],P[i][j])&&!cmp(P[i][j],P[i][j-1]))) sumt++;
            rk[P[i][j]]=sumt;
        }
    }
    // printf("? %d %d\n",cmp(1,4),cmp(4,1));
    for(int i=1;i<=tot;i++) rk[i]=sumt-rk[i]+1;
    // for(int i=1;i<=N;i++) printf("!! %d %d\n",i,rk[id[i]]);
    // for(int i=1;i<=tot;i++){
    //     printf("val=%d  ",val[i]);
    //     for(int j:H[i]) printf("%d ",j);puts("");
    // }
    // for(int i=1;i<=tot;i++) printf("!! %d %d\n",i,rk[i]);
    for(int i=1;i<=N;i++) add(rk[id[i]],1);
    dfs3(1,0);
    for(int i=1;i<=Q;i++) cout<<ans[i]<<'\n';
}
namespace sub{
    int N,Dep[maxn],st[20][maxn],dfn[maxn],T_in,lg[maxn];
    vector<int> E[maxn];
    void dfs(int x,int fa){
        dfn[x]=++T_in;Dep[x]=Dep[fa]+1;st[0][T_in]=fa;
        for(int v:E[x]) if(v!=fa) dfs(v,x);
    }
    int Get_Min(int x,int y){
        return dfn[x]<dfn[y]?x:y;
    }
    int Get_LCA(int x,int y){
        if(x==y) return x;
        if((x=dfn[x])>(y=dfn[y])) swap(x,y);
        int p=lg[y-x++];
        return Get_Min(st[p][x],st[p][y-(1<<p)+1]);
    }
    int Get_Dis(int x,int y){
        return Dep[x]+Dep[y]-2*Dep[Get_LCA(x,y)]+1;
    }
    void solve(){
        cin>>N;
        for(int i=1,u,v;i<N;i++) cin>>u>>v,E[u].pb(v),E[v].pb(u);
        dfs(1,0);
        lg[0]=-1;
        for(int i=1;i<=N;i++) lg[i]=lg[i>>1]+1;
        for(int i=1;i<20;i++) for(int j=1;j+(1<<i)-1<=N;j++) st[i][j]=Get_Min(st[i-1][j],st[i-1][j+(1<<i-1)]);
        int Q;cin>>Q;
        for(int i=1;i<=Q;i++){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(!ox){
                if(oy) cout<<1<<'\n';
                else if(s==t) cout<<1<<'\n';
                else cout<<0<<'\n';
            }
            else{
                if(oy) cout<<Get_Dis(s,t)<<'\n';
                else cout<<1<<'\n';
            }
        }
    }
}
namespace sub1{
    int pos,N;
    vector<int> E[maxn];
    vector<int> chk(int x,int y,int op){
        vector<int> c;c.clear();
        if(!op||x==y){
            c.pb(x);
            return c;
        }
        c.pb(x);if(x!=pos) c.pb(pos);if(y!=pos) c.pb(y);
        return c;
    }
    int Get_Dis(int x,int y){
        if(x==y) return 1;
        if(x==pos) return 2;
        if(y==pos) return 2;
        return 3;
    }
    void solve(){
        cin>>N;pos=1;
        for(int i=1,u,v;i<N;i++) cin>>u>>v,E[u].pb(v),E[v].pb(u);
        for(int i=1;i<=N;i++) if(E[i].size()==N-1) pos=i;
        int Q;cin>>Q;
        for(int i=1;i<=Q;i++){
            int s,t,ox,oy,r,ans=0;
            cin>>s>>t>>ox>>oy>>r;
            vector<int> a=chk(s,t,ox);
            vector<int> b=chk(t,s,oy);
            for(int x:a) for(int y:b) if(Get_Dis(x,y)<=r) ans++;
            cout<<ans<<'\n';
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c;cin>>c;
    if(c==2) sub::solve();
    else if(c==1) sub1::solve();
    else solve();
    return 0;
}