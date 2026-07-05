#include<bits/stdc++.h>
using namespace std;
#define fst first
#define scd second
#define rep(i,s,t) for(ll i=s;i<=t;++i)
#define dep(i,s,t) for(ll i=s;i>=t;--i)
#define endl '\n'
#define pb push_back
#define file(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);

using ll=long long;
using pii=pair<int,int>;
using pll=pair<ll,ll>;

const int N=5e3+10,mod=998244353;

vector<int> G[N];
ll fp(ll a,ll n){
    ll ret=1;
    while(n){
        if(n&1) ret=ret*a%mod;
        a=a*a%mod;
        n>>=1;
    }
    return ret;
}
ll inv(ll v){
    return fp(v,mod-2);
}
ll pw[N],ipw[N],pinv[N];
int g[N][N],f[N][N];
int c[N],tc[N<<1][N],tmp[N];
int sz[N],fa[N];
int t[N],cnt,qwq,ccnt;
int ans;
void add(int &u,int v){
    // (u<0)&&(u+=0);
    ((u+=v)>=mod)&&(u-=mod);
}
int now;
// bool flg;
void solve(int l,int r){
    // if(flg&&!tc[1][0]) cerr<<l<<' '<<r<<endl;
    // if(qwq==3) cerr<<l<<' '<<r<<' '<<now<<endl;
    // if(l>r) exit(0);
    if(l==r){
        int v=t[l];
        // if(qwq==3) cerr<<t[l]<<endl;
        int t=0;
        rep(i,0,ccnt){
            rep(j,1,sz[v]){
                int p=1ll*g[v][j]*c[i]%mod*j%mod*pinv[i+j]%mod;
                add(g[fa[v]][j+1],p);
                // if(fa[v]==1){
                    // cerr<<v<<' '<<i<<' '<<j<<' '<<p<<' '<<g[v][j]<<' '<<c[i]<<endl;
                // }
                // cerr<<c[i]<<endl;
                add(t,p);
            }
        }
        add(ans,1ll*(1-t)*sz[v]%mod+mod);
        return;
    }
    int ttt=++now;
    int mid=(l+r)>>1;
    rep(i,0,ccnt) tc[now][i]=c[i];
    // if(l==1&&r==3) cerr<<tc[now][0]<<endl;
    int tccnt=ccnt;
    rep(qaq,mid+1,r){
        int v=t[qaq];
        // rep(i,0,ccnt) tmp[i]=c[i];
        rep(i,0,ccnt)
            rep(j,0,sz[v]) add(tmp[i+j],1ll*c[i]*g[v][j]%mod);
        ccnt+=sz[v];
        rep(i,0,ccnt){
            c[i]=tmp[i];
            tmp[i]=0;
        }
    }
    solve(l,mid);
    ccnt=tccnt;
    rep(i,0,ccnt) c[i]=tc[ttt][i];

    // if(l==1&&r==3) cerr<<tc[now][0]<<endl;
    // if(l==1&&r==3) rep(i,0,ccnt) cerr<<c[i]<<' ';
    // cerr<<endl;
    rep(qaq,l,mid){
        int v=t[qaq];
        // rep(i,0,ccnt) tmp[i]=c[i];
        rep(i,0,ccnt)
            rep(j,0,sz[v]) add(tmp[i+j],1ll*c[i]*g[v][j]%mod);
        ccnt+=sz[v];
        rep(i,0,ccnt){
            c[i]=tmp[i];
            tmp[i]=0;
        }
    }
    solve(mid+1,r);
}
void dfs(int u,int fa){
    ::fa[u]=fa;
    sz[u]=1;
    f[u][0]=1;
    // cnt=0;
    for(int v:G[u]) if(v!=fa){
        // cerr<<u<<' '<<v<<endl;
        dfs(v,u);
        // t[++cnt]=v;
        // rep(i,0,sz[u]) tmp[i]=f[u][i];
        // cerr<<u<<' '<<v<<' '<<sz[u]<<' '<<sz[v]<<endl;
        rep(i,0,sz[u])
            rep(j,1,sz[v]) add(tmp[i+j],1ll*f[u][i]*g[v][j]%mod);
        sz[u]+=sz[v];
        rep(i,0,sz[u]){
            f[u][i]=tmp[i];
            tmp[i]=0;
        }
    }
    // cerr<<u<<' '<<cnt<<endl;
    if((G[u].size()==1&&u!=1)||!G[u].size()){
        f[u][0]=0;
        f[u][1]=1;
        g[u][1]=1;
    }
    else{
        qwq=sz[u];
        cnt=0;
        for(int v:G[u]) if(v!=fa) t[++cnt]=v;
        // if(u==2){
        //     flg=1;
        // }
        // rep(i,1,cnt) cerr<<t[i]<<' ';
        // cerr<<endl;
        now=0;ccnt=0;
        c[0]=1;
        rep(i,1,sz[u]) c[i]=0;
        // if(cnt==0) cerr<<u<<endl;
        solve(1,cnt);
        // if(u==2) flg=0;
    }
}
void __solve(){
    // cerr<<inv(10)*3%mod<<endl;
    ans=0;
    int n;cin>>n;
    memset(f,0,sizeof(f));memset(g,0,sizeof(g));
    rep(i,1,n) G[i].clear();
    pw[0]=1;
    rep(i,1,n) pw[i]=pw[i-1]*i%mod;
    ipw[n]=inv(pw[n]);
    dep(i,n-1,0) ipw[i]=ipw[i+1]*(i+1)%mod;
    rep(i,1,n) pinv[i]=ipw[i]*pw[i-1]%mod;
    // rep(i,1,n) cerr<<pinv[i]<<' ';
    // cerr<<endl;
    rep(i,2,n){
        int u,v;
        cin>>u>>v;
        G[u].pb(v);G[v].pb(u);
    }
    dfs(1,0);
    // cerr<<endl;
    // rep(i,1,n) rep(j,1,n) cerr<<f[i][j]<<" \n"[j==n];
    // cerr<<endl;
    // rep(i,1,n) rep(j,1,n) cerr<<g[i][j]<<" \n"[j==n];
    cout<<(ans%mod+mod)%mod<<endl;
}
int main(){
#ifndef DEBUG
    file(recollector)
#endif
    int c,t=1;
    cin>>c>>t;
    while(t--) __solve();
    return 0;
}