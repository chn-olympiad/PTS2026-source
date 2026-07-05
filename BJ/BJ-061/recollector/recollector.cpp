#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll mod=998244353;
ll ksm(ll a,ll b){
    ll res=1;
    while(b){
        if(b&1) res=res*a%mod;
        a=a*a%mod;
        b/=2;
    }
    return res;
}
int n;
ll f[5005][5005];
ll son[5005],sz[5005],mxlen[5005];
vector<int> V[5005];
ll g[5005],h[5005],tg[5005];
ll inv[5005];
void upd(ll &x,ll y){
    x+=y;
    if(x>=mod) x-=mod;
}
void dfs1(int u,int fa){
    sz[u]=1;
    mxlen[u]=1;
    son[u]=0;
    for(int v:V[u]){
        if(v==fa) continue;
        dfs1(v,u);
        sz[u]+=sz[v];
        if(!son[u]||mxlen[v]+1>mxlen[u]) son[u]=v;
        mxlen[u]=max(mxlen[u],mxlen[v]+1);
    }
}
ll pre[5005][5005],suf[5005][5005];
int pos[5005],psw[5005],ssw[5005];
void dfs2(int u,int fa){
    int cntson=0;
    for(int v:V[u]){
        if(v==fa) continue;
        dfs2(v,u);
        cntson++;
    }
    for(int i=0;i<=mxlen[u];i++) g[i]=f[u][i]=0;
    if(cntson==0){
        f[u][1]=1;
        return;
    }
    if(cntson==1){
        h[son[u]]=1;
        for(int i=1;i<=mxlen[u];i++) upd(f[u][i],f[son[u]][i-1]);
        return;
    }
    int idx=0,s=0;
    pre[0][0]=1;
    for(int v:V[u]){
        if(v==fa) continue;
        for(int x=0;x<=s+mxlen[v];x++) pre[idx+1][x]=0;
        for(int i=s;i>=0;i--){
            for(int j=1;j<=mxlen[v];j++) upd(pre[idx+1][i+j],pre[idx][i]*f[v][j]%mod);
        }
        s+=mxlen[v];
        idx++;
        pos[v]=idx;
        psw[v]=s;
    }
    idx++;
    suf[idx][0]=1;
    for(int x=1;x<=sz[u];x++) suf[idx][x]=0;
    s=0;
    for(int t=(int)V[u].size()-1;t>=0;t--){
        int v=V[u][t];
        if(v==fa) continue;
        for(int x=0;x<=s+mxlen[v];x++) suf[idx-1][x]=0;
        for(int i=s;i>=0;i--){
            for(int j=1;j<=mxlen[v];j++) upd(suf[idx-1][i+j],suf[idx][i]*f[v][j]%mod);
        }
        s+=mxlen[v];
        ssw[v]=s;
        idx--;
    }
    for(int v:V[u]){
        if(v==fa) continue;
        for(int all=1;all<=s-mxlen[v];all++){
            g[all]=0;
        }
        for(int x=0;x<=psw[v]-mxlen[v];x++) for(int y=0;y<=ssw[v]-mxlen[v];y++){
            upd(g[x+y],pre[pos[v]-1][x]*suf[pos[v]+1][y]%mod);
        }
        for(int i=1;i<=mxlen[v];i++){
            for(int all=1;all<=s-mxlen[v];all++){
                ll coef=f[v][i]*g[all]%mod*i%mod*inv[all+i]%mod;
                upd(f[u][i+1],coef);
                // if(v==2&&coef) cout<<i<<" "<<all<<"\n";
                upd(h[v],coef);
            }
        }
    }
    // g[0]=1;
    // int s=0;
    // for(int v:V[u]){
    //     if(v==fa) continue;
        // for(int j=0;j<=s+mxlen[son[u]];j++) tg[i]=0;
        // for(int i=s;i>=0;i--){
        //     for(int j=1;j<=mxlen[son[u]];j++) upd(tg[i+j],g[i]*f[v][j]%mod);
        // }
        // for(int i=mxlen[v]+1;i>=1;i--){
        //     for(int j=s;j>=1;j--){
        //         ll coef=f[v][i-1]*tg[j]%mod*inv[j+i-1]%mod;
        //         upd(f[u][i],coef);
                
        //     } 
        // }
        // for(int i=s;i>=0;i--){
        //     for(int j=1;j<=mxlen[v];j++) upd(g[i+j],g[i]*f[v][j]%mod);
        //     g[i]=0;
        // }
        // s+=mxlen[v];
    // }
    // for(int i=1;i<=mxlen[u];i++){
    //     for(int j=1;j<=s;j++){
    //         ll coef=f[son[u]][i-1]*g[j]%mod*inv[j+i-1]%mod;
    //         upd(f[u][i],coef);
    //         upd(h[son[u]],coef);
    //     }
    // }
    // for(int i=s;i>=0;i--){
    //     for(int j=1;j<=mxlen[son[u]];j++) upd(g[i+j],g[i]*f[v][j]%mod);
    // }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++) V[i].clear();
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        V[u].push_back(v);
        V[v].push_back(u);
    }
    dfs1(1,0);
    for(int i=1;i<=n;i++){
        inv[i]=ksm(i,mod-2);
        h[i]=0;
    }
    dfs2(1,0);
    ll ans=0;
    // for(int i=2;i<=n;i++) cerr<<h[i]<<"\n";
    for(int i=2;i<=n;i++) upd(ans,(mod+1-h[i])*sz[i]%mod);
    cout<<ans<<"\n";
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--) solve();
    return 0;
}